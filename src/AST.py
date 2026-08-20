from dataclasses import dataclass
from typing import Optional, List, Union

# ---------------------- AST 节点定义 ----------------------
@dataclass
class IntLit:
    val: int

@dataclass
class Var:
    name: str

@dataclass
class BinOp:
    op: str # '+', '-', '*', '/'
    lhs: 'Expr'
    rhs: 'Expr'

Expr = Union[IntLit, Var, BinOp]

@dataclass
class AssignStmt:
    ident: str
    expr: Expr

# ---------------------- 词法分析器 Lexer ----------------------
class Token:
    def __init__(self, kind: str, value: str):
        self.kind = kind    # ID, INT, EQ, PLUS, MINUS, MUL, DIV, LPAREN, RPAREN, NEWLINE, EOF
        self.value = value

class Lexer:
    def __init__(self, src: str):
        self.src = src
        self.pos = 0
    
    def peek_char(self) -> Optional[str]:
        if self.pos < len(self.src):
            return self.src[self.pos]
        return None
    
    def consume_char(self):
        self.pos += 1

    def skip_whitespace(self):
        while (c := self.peek_char()) is not None and c in " \t":
            self.consume_char()
    
    def next_token(self) -> Token:
        self.skip_whitespace()
        c = self.peek_char()
        if c is None:
            return Token('EOF', '')
        if c == '\n':
            self.consume_char()
            return Token('NEWLINE', '\n')
        if c == '=':
            self.consume_char()
            return Token('EQ', '=')
        if c == '+':
            self.consume_char()
            return Token('PLUS', '+')
        if c == '-':
            self.consume_char()
            return Token('MINUS', '-')
        if c == '*':
            self.consume_char()
            return Token('MUL', '*')
        if c == '/':
            self.consume_char()
            return Token('DIV', '/')
        if c == '(':
            self.consume_char()
            return Token('LPAREN', '(')
        if c == ')':
            self.consume_char()
            return Token('RPAREN', ')')
        # variable or identifier
        if c.isalpha() or c == '_':
            buf = []
            while (ch := self.peek_char()) is not None and (ch.isalnum() or ch == '_'):
                buf.append(ch)
                self.consume_char()
            return Token('ID', ''.join(buf))
        # integer literal
        if c.isdigit():
            buf = []
            while (ch := self.peek_char()) is not None and ch.isdigit():
                buf.append(ch)
                self.consume_char()
            return Token('INT', ''.join(buf))
        raise SyntaxError(f"Unexpected character: {c}")

# ---------------------- 递归下降 Parser ----------------------
class Parser:
    def __init__(self, lexer: Lexer):
        self.lexer = lexer
        self.cur_token: Token = self.lexer.next_token()
    
    def advance(self):
        self.cur_token = self.lexer.next_token()
    
    def expect(self, kind: str):
        if self.cur_token.kind != kind:
            raise SyntaxError(f"Expected token {kind}, got {self.cur_token.kind}")
        self.advance()
    
    # program ::= ( statement )*
    def parse_program(self) -> List[AssignStmt]:
        stmts = []
        while self.cur_token.kind != 'EOF':
            stmts.append(self.parse_statement())
        return stmts
    
    # statement ::= assign_stmt
    def parse_statement(self) -> AssignStmt:
        return self.parse_assign_stmt()
    
    # assign_stmt ::= identifier '=' expression '\n'
    def parse_assign_stmt(self) -> AssignStmt:
        ident = self.cur_token.value
        self.expect('ID')
        self.expect('EQ')
        expr = self.parse_expression()
        self.expect('NEWLINE')
        return AssignStmt(ident, expr)
    
    # expression :: additive_expr
    def parse_expression(self) -> Expr:
        return self.parse_additive()
    
    # additive_expr ::= multiplicative_expr (('+' | '-') multiplicative_expr)*
    def parse_additive(self) -> Expr:
        lhs = self.parse_multiplicative()
        while self.cur_token.kind in ('PLUS', 'MINUS'):
            op = self.cur_token.value
            self.advance()
            rhs = self.parse_multiplicative()
            lhs = BinOp(op, lhs, rhs)
        return lhs

    # multiplicative_expr ::= primary_expr (('*' | '/') primary_expr)*
    def parse_multiplicative(self) -> Expr:
        lhs = self.parse_primary()
        while self.cur_token.kind in ('MUL', 'DIV'):
            op = self.cur_token.value
            self.advance()
            rhs = self.parse_primary()
            lhs = BinOp(op, lhs, rhs)
        return lhs

    # primary_expr ::= integer | identifier | '(' expression ')'
    def parse_primary(self) -> Expr:
        tok = self.cur_token
        if tok.kind == 'INT':
            self.advance()
            return IntLit(int(tok.value))
        elif tok.kind == 'ID':
            self.advance()
            return Var(tok.value)
        elif tok.kind == 'LPAREN':
            self.advance()
            expr = self.parse_expression()
            self.expect('RPAREN')
            return expr
        else:
            raise SyntaxError(f"Unexpected token: {tok}")

# ---------------------- 简单求值器（测试用） ----------------------
def evaluate(expr: Expr, env: dict) -> int:
    if isinstance(expr, IntLit):
        return expr.val
    elif isinstance(expr, Var):
        if expr.name not in env:
            raise NameError(f"Undefined variable {expr.name}")
        return env[expr.name]
    elif isinstance(expr, BinOp):
        lhs = evaluate(expr.lhs, env)
        rhs = evaluate(expr.rhs, env)
        if expr.op == "+":
            return lhs + rhs
        elif expr.op == "-":
            return lhs - rhs
        elif expr.op == "*":
            return lhs * rhs
        elif expr.op == "/":
            return lhs // rhs  # 整数整除
        else:
            raise ValueError(f"Unknown op {expr.op}")

def run(source: str):
    lex = Lexer(source)
    parser = Parser(lex)
    program = parser.parse_program()
    env = {}
    for stmt in program:
        val = evaluate(stmt.expr, env)
        env[stmt.ident] = val
        print(f"{stmt.ident} = {val}")
    return env

# ---------------------- 测试样例 ----------------------
if __name__ == "__main__":
    test_src = """a = 10
b = a + 5 * (2 + 3)
c = (b - 5) / 10
"""
    run(test_src)