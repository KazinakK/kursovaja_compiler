#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace mini {

enum class TypeKind {
    Int,
    Float,
    Bool,
    Void,
    Error
};

inline const char* to_string(TypeKind type) {
    switch (type) {
    case TypeKind::Int: return "int";
    case TypeKind::Float: return "float";
    case TypeKind::Bool: return "bool";
    case TypeKind::Void: return "void";
    case TypeKind::Error: return "<error>";
    }
    return "<unknown>";
}

inline bool is_numeric(TypeKind type) {
    return type == TypeKind::Int || type == TypeKind::Float;
}

inline bool is_scalar(TypeKind type) {
    return type == TypeKind::Int || type == TypeKind::Float || type == TypeKind::Bool;
}

class Expr;
class Stmt;
class BlockStmt;
class FunctionDecl;

using ExprPtr = std::unique_ptr<Expr>;
using StmtPtr = std::unique_ptr<Stmt>;
using FunctionPtr = std::unique_ptr<FunctionDecl>;
using ExprList = std::vector<ExprPtr>;
using StmtList = std::vector<StmtPtr>;
using FunctionList = std::vector<FunctionPtr>;

struct Param {
    std::string name;
    TypeKind type = TypeKind::Int;

    Param() = default;
    Param(std::string n, TypeKind t) : name(std::move(n)), type(t) {}
};

using ParamList = std::vector<Param>;

class Node {
public:
    int line = 1;
    int column = 1;
    virtual ~Node() = default;
};

class Expr : public Node {
public:
    TypeKind type = TypeKind::Error;
    bool is_lvalue = false;
    virtual ~Expr() = default;
};

class Stmt : public Node {
public:
    virtual ~Stmt() = default;
};

class IntLiteralExpr final : public Expr {
public:
    std::int64_t value;
    explicit IntLiteralExpr(std::int64_t v) : value(v) {}
};

class FloatLiteralExpr final : public Expr {
public:
    double value;
    explicit FloatLiteralExpr(double v) : value(v) {}
};

class BoolLiteralExpr final : public Expr {
public:
    bool value;
    explicit BoolLiteralExpr(bool v) : value(v) {}
};

class VarExpr final : public Expr {
public:
    std::string name;
    explicit VarExpr(std::string n) : name(std::move(n)) {}
};

enum class UnaryOp {
    Negate,
    LogicalNot
};

class UnaryExpr final : public Expr {
public:
    UnaryOp op;
    ExprPtr operand;

    UnaryExpr(UnaryOp o, Expr* e) : op(o), operand(e) {}
};

enum class BinaryOp {
    Add,
    Sub,
    Mul,
    Div,
    Mod,
    Less,
    LessEqual,
    Greater,
    GreaterEqual,
    Equal,
    NotEqual,
    LogicalAnd,
    LogicalOr
};

class BinaryExpr final : public Expr {
public:
    BinaryOp op;
    ExprPtr lhs;
    ExprPtr rhs;

    BinaryExpr(BinaryOp o, Expr* l, Expr* r) : op(o), lhs(l), rhs(r) {}
};

class AssignExpr final : public Expr {
public:
    std::string name;
    ExprPtr value;

    AssignExpr(std::string n, Expr* v) : name(std::move(n)), value(v) {}
};

class TernaryExpr final : public Expr {
public:
    ExprPtr condition;
    ExprPtr then_expr;
    ExprPtr else_expr;

    TernaryExpr(Expr* c, Expr* t, Expr* e) : condition(c), then_expr(t), else_expr(e) {}
};

class CastExpr final : public Expr {
public:
    ExprPtr operand;
    TypeKind target;

    CastExpr(Expr* e, TypeKind t) : operand(e), target(t) {}
};

class CallExpr final : public Expr {
public:
    std::string callee;
    ExprList args;

    CallExpr(std::string c, ExprList&& a) : callee(std::move(c)), args(std::move(a)) {}
};

class BlockStmt final : public Stmt {
public:
    StmtList statements;
};

class LetStmt final : public Stmt {
public:
    std::string name;
    TypeKind declared_type;
    ExprPtr initializer;

    LetStmt(std::string n, TypeKind t, Expr* init)
        : name(std::move(n)), declared_type(t), initializer(init) {}
};

class ExprStmt final : public Stmt {
public:
    ExprPtr expr;
    explicit ExprStmt(Expr* e) : expr(e) {}
};

class ReturnStmt final : public Stmt {
public:
    ExprPtr value;
    explicit ReturnStmt(Expr* v) : value(v) {}
};

class IfStmt final : public Stmt {
public:
    ExprPtr condition;
    std::unique_ptr<BlockStmt> then_block;
    std::unique_ptr<BlockStmt> else_block;

    IfStmt(Expr* c, BlockStmt* t, BlockStmt* e = nullptr)
        : condition(c), then_block(t), else_block(e) {}
};

class ForRangeStmt final : public Stmt {
public:
    std::string var_name;
    ExprPtr start;
    ExprPtr end;
    bool inclusive = false;
    std::unique_ptr<BlockStmt> body;

    ForRangeStmt(std::string n, Expr* s, Expr* e, bool inc, BlockStmt* b)
        : var_name(std::move(n)), start(s), end(e), inclusive(inc), body(b) {}
};

class FunctionDecl final : public Node {
public:
    std::string name;
    ParamList params;
    TypeKind return_type = TypeKind::Int;
    std::unique_ptr<BlockStmt> body;

    FunctionDecl(std::string n, ParamList&& p, TypeKind ret, BlockStmt* b)
        : name(std::move(n)), params(std::move(p)), return_type(ret), body(b) {}
};

class Program final : public Node {
public:
    FunctionList functions;
};

} // namespace mini
