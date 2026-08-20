## DSL 语法说明

> 
> 本项目自研小型算术 DSL，支持整数字面量、变量赋值、加减乘除四则运算、圆括号，运算符遵循数学优先级：`* /` 高于 `+ -`，括号可改变运算优先级；语句以换行分隔。

## BNF 范式

```
program        ::= ( statement )*
statement      ::= assign_stmt
assign_stmt    ::= identifier "=" expression "\n"
expression     ::= additive_expr
additive_expr  ::= multiplicative_expr ( ( "+" | "-" ) multiplicative_expr )*
multiplicative_expr ::= primary_expr ( ( "*" | "/" ) primary_expr )*
primary_expr   ::= integer_literal | identifier | "(" expression ")"

identifier     ::= [a-zA-Z_][a-zA-Z0-9_]*
integer_literal ::= [0-9]+
```

## 语法释义

1. `program`：整个程序，由多条语句组成
2. `statement`：单条语句，目前只有变量赋值语句
3. `assign_stmt`：赋值语句，格式 `变量 = 表达式`
4. `additive_expr`：加减表达式；**优先级低于乘除**
5. `multiplicative_expr`：乘除表达式；**优先级高于加减**
6. `primary_expr`：基础单元：整数、变量名、带括号表达式
7. `identifier`：变量名：字母 / 下划线开头，后续可接数字字母下划线
8. `integer_literal`：十进制非负整数

## 合法示例

```
a = 10 + 20 * 5
b = (3 + 7) * (10 - 2)
c = a / b
```

## 非法情况（本 DSL 不支持）

- 负数字面量 `-5`（可写成 `0 - 5`）
- 浮点数
- 分号结束语句；只使用换行分割语句

## 简历 / 面试口述描述

> 
> 为项目设计简易算术 DSL，使用 BNF 定义语法；区分加减、乘除两层表达式，天然处理运算符优先级，支持括号改变运算顺序；语句为变量赋值语句；词法单元包含整数字面量、标识符、运算符与括号。