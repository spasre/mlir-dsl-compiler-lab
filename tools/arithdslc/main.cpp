#include "arithdsl/AST/ASTPrinter.h"
#include "arithdsl/Lowering/Lowering.h"
#include "arithdsl/Main/CompilerDriver.h"

#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct Options {
    bool emitAst = false;
    bool emitOptimizedAst = false;
    bool emitHighLevelIr = false;
    bool emitLoweredIr = false;
    bool emitStats = false;
    bool run = false;
    int benchmarkIterations = 0;
    std::string inputPath;
};

struct ProgramStats {
    std::size_t statements = 0;
    std::size_t integerExprs = 0;
    std::size_t variableExprs = 0;
    std::size_t binaryExprs = 0;
};

struct BenchmarkResult {
    long long rawMicros = 0;
    long long optimizedMicros = 0;
    long long lastRawReturn = 0;
    long long lastOptimizedReturn = 0;
};

std::string readFileOrThrow(const std::string &path) {
    std::ifstream input(path);
    if (!input.is_open()) {
        throw std::runtime_error("failed to open input file: " + path);
    }

    std::ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

void printUsage() {
    std::cout
        << "Usage: arithdslc [options] <input.dsl>\n"
        << "Options:\n"
        << "  --emit-ast         Print the raw AST\n"
        << "  --emit-opt-ast     Print the optimized AST\n"
        << "  --emit-ir          Print the high-level arithdsl IR\n"
        << "  --emit-lowered     Print the lowered arith/func IR\n"
        << "  --stats            Print raw/optimized program statistics\n"
        << "  --benchmark N      Benchmark raw vs optimized execution for N iterations\n"
        << "  --run              Execute the program with the built-in interpreter\n"
        << "  --all              Print every stage and execute the program\n";
}

int parsePositiveInt(const std::string &text, const std::string &optionName) {
    std::size_t parsed = 0;
    const long long value = std::stoll(text, &parsed);
    if (parsed != text.size() || value <= 0 || value > std::numeric_limits<int>::max()) {
        throw std::runtime_error("invalid value for " + optionName + ": " + text);
    }
    return static_cast<int>(value);
}

Options parseOptions(int argc, char **argv) {
    Options options;

    for (int index = 1; index < argc; ++index) {
        const std::string arg = argv[index];
        if (arg == "--emit-ast") {
            options.emitAst = true;
        } else if (arg == "--emit-opt-ast") {
            options.emitOptimizedAst = true;
        } else if (arg == "--emit-ir") {
            options.emitHighLevelIr = true;
        } else if (arg == "--emit-lowered") {
            options.emitLoweredIr = true;
        } else if (arg == "--stats") {
            options.emitStats = true;
        } else if (arg == "--benchmark") {
            if (index + 1 >= argc) {
                throw std::runtime_error("missing iteration count for --benchmark");
            }
            options.benchmarkIterations = parsePositiveInt(argv[++index], "--benchmark");
        } else if (arg.rfind("--benchmark=", 0) == 0) {
            options.benchmarkIterations = parsePositiveInt(arg.substr(12), "--benchmark");
        } else if (arg == "--run") {
            options.run = true;
        } else if (arg == "--all") {
            options.emitAst = true;
            options.emitOptimizedAst = true;
            options.emitHighLevelIr = true;
            options.emitLoweredIr = true;
            options.emitStats = true;
            options.run = true;
        } else if (arg == "--help" || arg == "-h") {
            printUsage();
            std::exit(0);
        } else if (!arg.empty() && arg[0] == '-') {
            throw std::runtime_error("unknown option: " + arg);
        } else if (options.inputPath.empty()) {
            options.inputPath = arg;
        } else {
            throw std::runtime_error("multiple input files are not supported");
        }
    }

    if (options.inputPath.empty()) {
        throw std::runtime_error("missing input file");
    }

    if (!options.emitAst && !options.emitOptimizedAst && !options.emitHighLevelIr &&
        !options.emitLoweredIr && !options.emitStats && !options.run &&
        options.benchmarkIterations == 0) {
        options.emitAst = true;
        options.emitOptimizedAst = true;
        options.emitHighLevelIr = true;
        options.emitLoweredIr = true;
        options.emitStats = true;
        options.run = true;
    }

    return options;
}

void printStageHeader(const char *title) {
    std::cout << "== " << title << " ==\n";
}

void collectExprStats(const arithdsl::Expr &expr, ProgramStats &stats) {
    if (dynamic_cast<const arithdsl::IntegerExpr *>(&expr)) {
        ++stats.integerExprs;
        return;
    }

    if (dynamic_cast<const arithdsl::VariableExpr *>(&expr)) {
        ++stats.variableExprs;
        return;
    }

    const auto *binary = dynamic_cast<const arithdsl::BinaryExpr *>(&expr);
    ++stats.binaryExprs;
    collectExprStats(*binary->lhs(), stats);
    collectExprStats(*binary->rhs(), stats);
}

ProgramStats collectProgramStats(const arithdsl::Program &program) {
    ProgramStats stats;
    stats.statements = program.statements().size();
    for (const auto &stmt : program.statements()) {
        const auto *assign = dynamic_cast<const arithdsl::AssignStmt *>(stmt.get());
        collectExprStats(*assign->value(), stats);
    }
    return stats;
}

std::size_t countHighLevelIROps(const std::string &ir) {
    std::size_t count = 0;
    std::istringstream input(ir);
    std::string line;
    while (std::getline(input, line)) {
        if (line.find(" = arithdsl.") != std::string::npos) {
            ++count;
        }
    }
    return count;
}

std::size_t countLoweredIROps(const std::string &ir) {
    std::size_t count = 0;
    std::istringstream input(ir);
    std::string line;
    while (std::getline(input, line)) {
        if (line.find(" = arith.") != std::string::npos) {
            ++count;
        }
    }
    return count;
}

void printStatsTable(const ProgramStats &rawStats,
                     const ProgramStats &optimizedStats,
                     std::size_t rawHighLevelOps,
                     std::size_t optimizedHighLevelOps,
                     std::size_t rawLoweredOps,
                     std::size_t optimizedLoweredOps) {
    auto printRow = [](const char *name, std::size_t rawValue, std::size_t optimizedValue) {
        std::cout << std::left << std::setw(22) << name
                  << std::setw(12) << rawValue
                  << std::setw(12) << optimizedValue;
        if (rawValue == 0) {
            std::cout << "n/a\n";
            return;
        }
        const double reduction =
            100.0 * static_cast<double>(rawValue - optimizedValue) / static_cast<double>(rawValue);
        std::cout << std::fixed << std::setprecision(1) << reduction << "%\n";
    };

    std::cout << std::left
              << std::setw(22) << "metric"
              << std::setw(12) << "raw"
              << std::setw(12) << "optimized"
              << "reduction\n";
    std::cout << std::string(58, '-') << '\n';
    printRow("statements", rawStats.statements, optimizedStats.statements);
    printRow("integer exprs", rawStats.integerExprs, optimizedStats.integerExprs);
    printRow("variable exprs", rawStats.variableExprs, optimizedStats.variableExprs);
    printRow("binary exprs", rawStats.binaryExprs, optimizedStats.binaryExprs);
    printRow("high-level IR ops", rawHighLevelOps, optimizedHighLevelOps);
    printRow("lowered IR ops", rawLoweredOps, optimizedLoweredOps);
    std::cout.unsetf(std::ios::floatfield);
    std::cout << std::setprecision(6);
}

BenchmarkResult benchmarkPrograms(const arithdsl::Program &rawProgram,
                                  const arithdsl::Program &optimizedProgram,
                                  int iterations) {
    BenchmarkResult result;

    const auto rawStart = std::chrono::steady_clock::now();
    for (int i = 0; i < iterations; ++i) {
        result.lastRawReturn = arithdsl::executeProgram(rawProgram).returnValue;
    }
    const auto rawEnd = std::chrono::steady_clock::now();

    const auto optimizedStart = std::chrono::steady_clock::now();
    for (int i = 0; i < iterations; ++i) {
        result.lastOptimizedReturn = arithdsl::executeProgram(optimizedProgram).returnValue;
    }
    const auto optimizedEnd = std::chrono::steady_clock::now();

    result.rawMicros =
        std::chrono::duration_cast<std::chrono::microseconds>(rawEnd - rawStart).count();
    result.optimizedMicros =
        std::chrono::duration_cast<std::chrono::microseconds>(optimizedEnd - optimizedStart).count();
    return result;
}

void printBenchmarkResult(const BenchmarkResult &result, int iterations) {
    std::cout << "iterations = " << iterations << '\n';
    std::cout << "raw_time_us = " << result.rawMicros << '\n';
    std::cout << "optimized_time_us = " << result.optimizedMicros << '\n';
    if (result.optimizedMicros > 0) {
        const double speedup =
            static_cast<double>(result.rawMicros) / static_cast<double>(result.optimizedMicros);
        const double savings =
            100.0 * static_cast<double>(result.rawMicros - result.optimizedMicros) /
            static_cast<double>(result.rawMicros == 0 ? 1 : result.rawMicros);
        std::cout << std::fixed << std::setprecision(2)
                  << "speedup = " << speedup << "x\n"
                  << "time_saved = " << savings << "%\n";
        std::cout.unsetf(std::ios::floatfield);
        std::cout << std::setprecision(6);
    }
    std::cout << "raw_return = " << result.lastRawReturn << '\n';
    std::cout << "optimized_return = " << result.lastOptimizedReturn << '\n';
}

} // namespace

int main(int argc, char **argv) {
    if (argc < 2) {
        printUsage();
        return 1;
    }

    try {
        const Options options = parseOptions(argc, argv);
        const std::string source = readFileOrThrow(options.inputPath);
        const auto report = arithdsl::compileProgram(source);

        if (options.emitAst) {
            printStageHeader("Raw AST");
            arithdsl::printAST(*report.rawProgram, std::cout);
            std::cout << '\n';
        }

        if (options.emitOptimizedAst) {
            printStageHeader("Optimized AST");
            arithdsl::printAST(*report.optimizedProgram, std::cout);
            std::cout << '\n';
        }

        if (options.emitHighLevelIr) {
            printStageHeader("High-Level IR");
            std::cout << report.optimizedHighLevelIR << '\n';
        }

        if (options.emitLoweredIr) {
            printStageHeader("Lowered IR");
            std::cout << report.optimizedLoweredIR << '\n';
        }

        if (options.emitStats) {
            printStageHeader("Stats");
            printStatsTable(collectProgramStats(*report.rawProgram),
                            collectProgramStats(*report.optimizedProgram),
                            countHighLevelIROps(report.rawHighLevelIR),
                            countHighLevelIROps(report.optimizedHighLevelIR),
                            countLoweredIROps(report.rawLoweredIR),
                            countLoweredIROps(report.optimizedLoweredIR));
            std::cout << '\n';
        }

        if (options.benchmarkIterations > 0) {
            printStageHeader("Benchmark");
            printBenchmarkResult(
                benchmarkPrograms(*report.rawProgram, *report.optimizedProgram, options.benchmarkIterations),
                options.benchmarkIterations);
            std::cout << '\n';
        }

        if (options.run) {
            printStageHeader("Execution");
            const auto result = arithdsl::executeProgram(*report.optimizedProgram);
            std::cout << "return = " << result.returnValue << '\n';
            std::cout << "symbols:\n";
            for (const auto &[name, value] : result.symbols) {
                std::cout << "  " << std::left << std::setw(12) << name << value << '\n';
            }
            std::cout << '\n';
        }
    } catch (const std::exception &ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
