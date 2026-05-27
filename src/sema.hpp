#pragma once

#include "ast.hpp"

#include <string>
#include <unordered_map>
#include <vector>

namespace mini {

class Driver;

class SemanticAnalyzer {
public:
    explicit SemanticAnalyzer(Driver& driver);
    bool analyze(Program& program);

private:
    struct Symbol {
        TypeKind type = TypeKind::Error;
    };

    struct FunctionInfo {
        TypeKind return_type = TypeKind::Error;
        ParamList params;
    };

    Driver& driver_;
    int errors_ = 0;
    TypeKind current_return_type_ = TypeKind::Error;

    std::unordered_map<std::string, FunctionInfo> functions_;
    std::vector<std::unordered_map<std::string, Symbol>> scopes_;

    void report(const std::string& msg);
    void collect_functions(const Program& program);
    void check_entry_point();
    void analyze_function(FunctionDecl& function);
    void analyze_block(BlockStmt& block, bool create_scope);
    void analyze_stmt(Stmt& stmt);
    TypeKind analyze_expr(Expr& expr);

    void push_scope();
    void pop_scope();
    bool declare_symbol(const std::string& name, TypeKind type);
    const Symbol* lookup_symbol(const std::string& name) const;

    bool require_bool_condition(Expr& expr, const std::string& context);
    bool can_assign(TypeKind dst, TypeKind src) const;
    TypeKind common_numeric(TypeKind a, TypeKind b) const;
};

} // namespace mini
