#pragma once

#include "ast.hpp"

#include <string>
#include <unordered_map>
#include <vector>

namespace mini {

class Driver;

class LlvmIrGenerator {
public:
    LlvmIrGenerator(Driver& driver, std::string target_triple);
    std::string generate(const Program& program);

private:
    struct IrValue {
        TypeKind type = TypeKind::Error;
        std::string value;
    };

    struct VariableInfo {
        TypeKind type = TypeKind::Error;
        std::string ptr;
    };

    struct FunctionInfo {
        TypeKind return_type = TypeKind::Error;
        ParamList params;
    };

    Driver& driver_;
    std::string target_triple_;
    std::string module_;
    std::vector<std::string> lines_;
    std::vector<std::unordered_map<std::string, VariableInfo>> scopes_;
    std::unordered_map<std::string, FunctionInfo> functions_;
    int temp_id_ = 0;
    int label_id_ = 0;
    bool block_terminated_ = false;
    TypeKind current_return_type_ = TypeKind::Int;

    void collect_functions(const Program& program);
    void gen_function(const FunctionDecl& fn);
    void gen_block(const BlockStmt& block, bool create_scope);
    void gen_stmt(const Stmt& stmt);
    IrValue gen_expr(const Expr& expr);

    IrValue gen_int_literal(const IntLiteralExpr& expr);
    IrValue gen_float_literal(const FloatLiteralExpr& expr);
    IrValue gen_bool_literal(const BoolLiteralExpr& expr);
    IrValue gen_var(const VarExpr& expr);
    IrValue gen_unary(const UnaryExpr& expr);
    IrValue gen_binary(const BinaryExpr& expr);
    IrValue gen_assignment(const AssignExpr& expr);
    IrValue gen_ternary(const TernaryExpr& expr);
    IrValue gen_cast_expr(const CastExpr& expr);
    IrValue gen_call(const CallExpr& expr);

    std::string fresh_temp();
    std::string fresh_label(const std::string& prefix);
    void emit(const std::string& line);
    void emit_label(const std::string& label);
    std::string llvm_type(TypeKind type) const;
    int llvm_align(TypeKind type) const;
    std::string zero_value(TypeKind type) const;
    std::string mangle_local(const std::string& name);
    std::string format_double(double value) const;

    IrValue cast_to(IrValue value, TypeKind target);
    IrValue cast_numeric_pair(IrValue& lhs, IrValue& rhs, TypeKind result_type);
    TypeKind common_numeric(TypeKind a, TypeKind b) const;

    void push_scope();
    void pop_scope();
    void declare_variable(const std::string& name, TypeKind type, const std::string& ptr);
    const VariableInfo* lookup_variable(const std::string& name) const;
};

} // namespace mini
