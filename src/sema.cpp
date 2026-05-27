#include "sema.hpp"
#include "driver.hpp"

#include <sstream>

namespace mini {

SemanticAnalyzer::SemanticAnalyzer(Driver& driver) : driver_(driver) {}

bool SemanticAnalyzer::analyze(Program& program) {
    errors_ = 0;
    functions_.clear();
    scopes_.clear();

    collect_functions(program);
    check_entry_point();

    for (auto& fn : program.functions) {
        analyze_function(*fn);
    }

    return errors_ == 0;
}

void SemanticAnalyzer::report(const std::string& msg) {
    driver_.errors.push_back("semantic error: " + msg);
    ++errors_;
}

void SemanticAnalyzer::collect_functions(const Program& program) {
    for (const auto& fn : program.functions) {
        FunctionInfo info;
        info.return_type = fn->return_type;
        info.params = fn->params;
        auto [it, inserted] = functions_.emplace(fn->name, std::move(info));
        if (!inserted) {
            report("duplicate function: " + fn->name);
        }
    }
}

void SemanticAnalyzer::check_entry_point() {
    auto it = functions_.find("compiled_fn");
    if (it == functions_.end()) {
        report("missing entry function: expected fn compiled_fn(arg: int) -> int");
        return;
    }
    if (it->second.return_type != TypeKind::Int || it->second.params.size() != 1 ||
        it->second.params[0].type != TypeKind::Int) {
        report("compiled_fn must have signature fn compiled_fn(arg: int) -> int");
    }
}

void SemanticAnalyzer::analyze_function(FunctionDecl& function) {
    scopes_.clear();
    push_scope();
    current_return_type_ = function.return_type;

    for (const auto& p : function.params) {
        declare_symbol(p.name, p.type);
    }
    analyze_block(*function.body, false);

    current_return_type_ = TypeKind::Error;
    scopes_.clear();
}

void SemanticAnalyzer::analyze_block(BlockStmt& block, bool create_scope) {
    if (create_scope) push_scope();
    for (auto& stmt : block.statements) {
        analyze_stmt(*stmt);
    }
    if (create_scope) pop_scope();
}

void SemanticAnalyzer::analyze_stmt(Stmt& stmt) {
    if (auto* block = dynamic_cast<BlockStmt*>(&stmt)) {
        analyze_block(*block, true);
        return;
    }

    if (auto* let = dynamic_cast<LetStmt*>(&stmt)) {
        if (!is_scalar(let->declared_type)) {
            report("variable '" + let->name + "' has invalid type");
        }
        if (!declare_symbol(let->name, let->declared_type)) {
            report("duplicate variable in current scope: " + let->name);
        }
        TypeKind init_type = TypeKind::Int;
        if (let->initializer) {
            init_type = analyze_expr(*let->initializer);
            if (!can_assign(let->declared_type, init_type)) {
                report("cannot initialize variable '" + let->name + "' of type " +
                       to_string(let->declared_type) + " with expression of type " +
                       to_string(init_type));
            }
        }
        return;
    }

    if (auto* expr_stmt = dynamic_cast<ExprStmt*>(&stmt)) {
        if (expr_stmt->expr) analyze_expr(*expr_stmt->expr);
        return;
    }

    if (auto* ret = dynamic_cast<ReturnStmt*>(&stmt)) {
        TypeKind actual = TypeKind::Void;
        if (ret->value) actual = analyze_expr(*ret->value);
        if (!can_assign(current_return_type_, actual)) {
            report("return type mismatch: expected " + std::string(to_string(current_return_type_)) +
                   ", got " + to_string(actual));
        }
        return;
    }

    if (auto* ifs = dynamic_cast<IfStmt*>(&stmt)) {
        if (ifs->condition) require_bool_condition(*ifs->condition, "if");
        if (ifs->then_block) analyze_block(*ifs->then_block, true);
        if (ifs->else_block) analyze_block(*ifs->else_block, true);
        return;
    }

    if (auto* fr = dynamic_cast<ForRangeStmt*>(&stmt)) {
        TypeKind start_ty = analyze_expr(*fr->start);
        TypeKind end_ty = analyze_expr(*fr->end);
        if (start_ty != TypeKind::Int || end_ty != TypeKind::Int) {
            report("for range bounds must have type int");
        }
        push_scope();
        if (!declare_symbol(fr->var_name, TypeKind::Int)) {
            report("duplicate loop variable: " + fr->var_name);
        }
        if (fr->body) analyze_block(*fr->body, true);
        pop_scope();
        return;
    }
}

TypeKind SemanticAnalyzer::analyze_expr(Expr& expr) {
    if (auto* e = dynamic_cast<IntLiteralExpr*>(&expr)) {
        e->type = TypeKind::Int;
        return e->type;
    }
    if (auto* e = dynamic_cast<FloatLiteralExpr*>(&expr)) {
        e->type = TypeKind::Float;
        return e->type;
    }
    if (auto* e = dynamic_cast<BoolLiteralExpr*>(&expr)) {
        e->type = TypeKind::Bool;
        return e->type;
    }
    if (auto* e = dynamic_cast<VarExpr*>(&expr)) {
        const Symbol* sym = lookup_symbol(e->name);
        if (!sym) {
            report("use of undeclared variable: " + e->name);
            e->type = TypeKind::Error;
        } else {
            e->type = sym->type;
            e->is_lvalue = true;
        }
        return e->type;
    }
    if (auto* e = dynamic_cast<UnaryExpr*>(&expr)) {
        TypeKind t = analyze_expr(*e->operand);
        if (e->op == UnaryOp::Negate) {
            if (!is_numeric(t)) report("unary '-' expects int or float");
            e->type = t;
        } else {
            if (t != TypeKind::Bool) report("operator '!' expects bool");
            e->type = TypeKind::Bool;
        }
        return e->type;
    }
    if (auto* e = dynamic_cast<BinaryExpr*>(&expr)) {
        TypeKind l = analyze_expr(*e->lhs);
        TypeKind r = analyze_expr(*e->rhs);
        switch (e->op) {
        case BinaryOp::Add:
        case BinaryOp::Sub:
        case BinaryOp::Mul:
        case BinaryOp::Div:
            if (!is_numeric(l) || !is_numeric(r)) report("arithmetic operator expects numeric operands");
            e->type = common_numeric(l, r);
            break;
        case BinaryOp::Mod:
            if (l != TypeKind::Int || r != TypeKind::Int) report("operator '%' expects int operands");
            e->type = TypeKind::Int;
            break;
        case BinaryOp::Less:
        case BinaryOp::LessEqual:
        case BinaryOp::Greater:
        case BinaryOp::GreaterEqual:
            if (!is_numeric(l) || !is_numeric(r)) report("comparison operator expects numeric operands");
            e->type = TypeKind::Bool;
            break;
        case BinaryOp::Equal:
        case BinaryOp::NotEqual:
            if (!(l == r || (is_numeric(l) && is_numeric(r)))) report("equality operands are incompatible");
            e->type = TypeKind::Bool;
            break;
        case BinaryOp::LogicalAnd:
        case BinaryOp::LogicalOr:
            if (l != TypeKind::Bool || r != TypeKind::Bool) report("logical operator expects bool operands");
            e->type = TypeKind::Bool;
            break;
        }
        return e->type;
    }
    if (auto* e = dynamic_cast<AssignExpr*>(&expr)) {
        const Symbol* sym = lookup_symbol(e->name);
        TypeKind value_ty = analyze_expr(*e->value);
        if (!sym) {
            report("assignment to undeclared variable: " + e->name);
            e->type = TypeKind::Error;
        } else {
            if (!can_assign(sym->type, value_ty)) {
                report("cannot assign expression of type " + std::string(to_string(value_ty)) +
                       " to variable '" + e->name + "' of type " + to_string(sym->type));
            }
            e->type = sym->type;
        }
        return e->type;
    }
    if (auto* e = dynamic_cast<TernaryExpr*>(&expr)) {
        require_bool_condition(*e->condition, "ternary condition");
        TypeKind then_ty = analyze_expr(*e->then_expr);
        TypeKind else_ty = analyze_expr(*e->else_expr);
        if (then_ty == else_ty) {
            e->type = then_ty;
        } else if (is_numeric(then_ty) && is_numeric(else_ty)) {
            e->type = common_numeric(then_ty, else_ty);
        } else {
            report("ternary branches must have compatible types");
            e->type = TypeKind::Error;
        }
        return e->type;
    }
    if (auto* e = dynamic_cast<CastExpr*>(&expr)) {
        TypeKind src = analyze_expr(*e->operand);
        if (!is_scalar(src) || !is_scalar(e->target)) {
            report("operator 'as' supports only scalar casts");
        }
        e->type = e->target;
        return e->type;
    }
    if (auto* e = dynamic_cast<CallExpr*>(&expr)) {
        auto it = functions_.find(e->callee);
        if (it == functions_.end()) {
            report("call to unknown function: " + e->callee);
            e->type = TypeKind::Error;
            for (auto& arg : e->args) analyze_expr(*arg);
            return e->type;
        }
        const auto& fn = it->second;
        if (e->args.size() != fn.params.size()) {
            report("function '" + e->callee + "' expects " + std::to_string(fn.params.size()) +
                   " arguments, got " + std::to_string(e->args.size()));
        }
        for (std::size_t i = 0; i < e->args.size(); ++i) {
            TypeKind actual = analyze_expr(*e->args[i]);
            if (i < fn.params.size() && !can_assign(fn.params[i].type, actual)) {
                report("argument " + std::to_string(i + 1) + " of function '" + e->callee +
                       "' has type " + to_string(actual) + ", expected " + to_string(fn.params[i].type));
            }
        }
        e->type = fn.return_type;
        return e->type;
    }

    expr.type = TypeKind::Error;
    return expr.type;
}

void SemanticAnalyzer::push_scope() {
    scopes_.push_back({});
}

void SemanticAnalyzer::pop_scope() {
    if (!scopes_.empty()) scopes_.pop_back();
}

bool SemanticAnalyzer::declare_symbol(const std::string& name, TypeKind type) {
    if (scopes_.empty()) push_scope();
    auto& scope = scopes_.back();
    return scope.emplace(name, Symbol{type}).second;
}

const SemanticAnalyzer::Symbol* SemanticAnalyzer::lookup_symbol(const std::string& name) const {
    for (auto it = scopes_.rbegin(); it != scopes_.rend(); ++it) {
        auto found = it->find(name);
        if (found != it->end()) return &found->second;
    }
    return nullptr;
}

bool SemanticAnalyzer::require_bool_condition(Expr& expr, const std::string& context) {
    TypeKind t = analyze_expr(expr);
    if (t != TypeKind::Bool) {
        report(context + " condition must have type bool, got " + to_string(t));
        return false;
    }
    return true;
}

bool SemanticAnalyzer::can_assign(TypeKind dst, TypeKind src) const {
    if (dst == TypeKind::Error || src == TypeKind::Error) return true;
    if (dst == src) return true;
    return dst == TypeKind::Float && src == TypeKind::Int;
}

TypeKind SemanticAnalyzer::common_numeric(TypeKind a, TypeKind b) const {
    if (a == TypeKind::Error || b == TypeKind::Error) return TypeKind::Error;
    if (a == TypeKind::Float || b == TypeKind::Float) return TypeKind::Float;
    return TypeKind::Int;
}

} // namespace mini
