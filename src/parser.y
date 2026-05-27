%{
#include "driver.hpp"
#include "ast.hpp"

#include <cstdlib>
#include <memory>
#include <string>

int yylex(void);
void yyerror(const char* message);

using namespace mini;
%}

%define parse.error verbose

%code requires {
#include "ast.hpp"
#include "driver.hpp"
}

%union {
    char* str;
    long long ival;
    double fval;
    mini::TypeKind type;
    bool boolean;
    mini::Expr* expr;
    mini::Stmt* stmt;
    mini::BlockStmt* block;
    mini::FunctionDecl* function;
    mini::FunctionList* functions;
    mini::Param* param;
    mini::ParamList* params;
    mini::StmtList* stmts;
    mini::ExprList* exprs;
}

%token FN "fn"
%token LET "let"
%token RETURN "return"
%token IF "if"
%token ELSE "else"
%token FOR "for"
%token IN "in"
%token TRUE "true"
%token FALSE "false"
%token INT_TYPE "int"
%token FLOAT_TYPE "float"
%token BOOL_TYPE "bool"
%token AS "as"

%token ARROW "->"
%token DOTDOT ".."
%token DOTDOT_EQ "..="
%token EQEQ "=="
%token NEQ "!="
%token LE "<="
%token GE ">="
%token ANDAND "&&"
%token OROR "||"

%token <str> IDENT
%token <ival> INT_LITERAL
%token <fval> FLOAT_LITERAL

%token LPAREN "("
%token RPAREN ")"
%token LBRACE "{"
%token RBRACE "}"
%token COLON ":"
%token COMMA ","
%token SEMICOLON ";"
%token QUESTION "?"
%token ASSIGN "="
%token PLUS "+"
%token MINUS "-"
%token STAR "*"
%token SLASH "/"
%token PERCENT "%"
%token BANG "!"
%token LT "<"
%token GT ">"

%right ASSIGN
%right QUESTION COLON
%left OROR
%left ANDAND
%left EQEQ NEQ
%left LT LE GT GE
%left PLUS MINUS
%left STAR SLASH PERCENT
%right BANG UMINUS
%left AS

%type <functions> function_list
%type <function> function
%type <params> param_list param_list_opt
%type <param> param
%type <type> type_specifier
%type <block> block
%type <stmts> statement_list
%type <stmt> statement
%type <expr> expression assignment_expression ternary_expression logical_or_expression logical_and_expression equality_expression relational_expression additive_expression multiplicative_expression unary_expression cast_expression postfix_expression primary_expression
%type <exprs> argument_list argument_list_opt
%type <boolean> range_op

%%

program
    : function_list
      {
          if (g_driver) {
              g_driver->program.functions = std::move(*$1);
          }
          delete $1;
      }
    ;

function_list
    : function_list function
      {
          $$ = $1;
          $$->push_back(FunctionPtr($2));
      }
    | function
      {
          $$ = new FunctionList();
          $$->push_back(FunctionPtr($1));
      }
    ;

function
    : FN IDENT LPAREN param_list_opt RPAREN ARROW type_specifier block
      {
          std::string name($2);
          std::free($2);
          $$ = new FunctionDecl(name, std::move(*$4), $7, $8);
          delete $4;
      }
    ;

param_list_opt
    : /* empty */
      {
          $$ = new ParamList();
      }
    | param_list
      {
          $$ = $1;
      }
    ;

param_list
    : param
      {
          $$ = new ParamList();
          $$->push_back(*$1);
          delete $1;
      }
    | param_list COMMA param
      {
          $$ = $1;
          $$->push_back(*$3);
          delete $3;
      }
    ;

param
    : IDENT COLON type_specifier
      {
          std::string name($1);
          std::free($1);
          $$ = new Param(name, $3);
      }
    ;

type_specifier
    : INT_TYPE   { $$ = TypeKind::Int; }
    | FLOAT_TYPE { $$ = TypeKind::Float; }
    | BOOL_TYPE  { $$ = TypeKind::Bool; }
    ;

block
    : LBRACE statement_list RBRACE
      {
          $$ = new BlockStmt();
          $$->statements = std::move(*$2);
          delete $2;
      }
    ;

statement_list
    : /* empty */
      {
          $$ = new StmtList();
      }
    | statement_list statement
      {
          $$ = $1;
          $$->push_back(StmtPtr($2));
      }
    ;

statement
    : LET IDENT COLON type_specifier ASSIGN expression SEMICOLON
      {
          std::string name($2);
          std::free($2);
          $$ = new LetStmt(name, $4, $6);
      }
    | RETURN expression SEMICOLON
      {
          $$ = new ReturnStmt($2);
      }
    | IF expression block
      {
          $$ = new IfStmt($2, $3);
      }
    | IF expression block ELSE block
      {
          $$ = new IfStmt($2, $3, $5);
      }
    | FOR IDENT IN expression range_op expression block
      {
          std::string name($2);
          std::free($2);
          $$ = new ForRangeStmt(name, $4, $6, $5, $7);
      }
    | block
      {
          $$ = $1;
      }
    | expression SEMICOLON
      {
          $$ = new ExprStmt($1);
      }
    ;

range_op
    : DOTDOT    { $$ = false; }
    | DOTDOT_EQ { $$ = true; }
    ;

expression
    : assignment_expression { $$ = $1; }
    ;

assignment_expression
    : IDENT ASSIGN assignment_expression
      {
          std::string name($1);
          std::free($1);
          $$ = new AssignExpr(name, $3);
      }
    | ternary_expression
      {
          $$ = $1;
      }
    ;

ternary_expression
    : logical_or_expression
      {
          $$ = $1;
      }
    | logical_or_expression QUESTION expression COLON ternary_expression
      {
          $$ = new TernaryExpr($1, $3, $5);
      }
    ;

logical_or_expression
    : logical_and_expression
      {
          $$ = $1;
      }
    | logical_or_expression OROR logical_and_expression
      {
          $$ = new BinaryExpr(BinaryOp::LogicalOr, $1, $3);
      }
    ;

logical_and_expression
    : equality_expression
      {
          $$ = $1;
      }
    | logical_and_expression ANDAND equality_expression
      {
          $$ = new BinaryExpr(BinaryOp::LogicalAnd, $1, $3);
      }
    ;

equality_expression
    : relational_expression
      {
          $$ = $1;
      }
    | equality_expression EQEQ relational_expression
      {
          $$ = new BinaryExpr(BinaryOp::Equal, $1, $3);
      }
    | equality_expression NEQ relational_expression
      {
          $$ = new BinaryExpr(BinaryOp::NotEqual, $1, $3);
      }
    ;

relational_expression
    : additive_expression
      {
          $$ = $1;
      }
    | relational_expression LT additive_expression
      {
          $$ = new BinaryExpr(BinaryOp::Less, $1, $3);
      }
    | relational_expression LE additive_expression
      {
          $$ = new BinaryExpr(BinaryOp::LessEqual, $1, $3);
      }
    | relational_expression GT additive_expression
      {
          $$ = new BinaryExpr(BinaryOp::Greater, $1, $3);
      }
    | relational_expression GE additive_expression
      {
          $$ = new BinaryExpr(BinaryOp::GreaterEqual, $1, $3);
      }
    ;

additive_expression
    : multiplicative_expression
      {
          $$ = $1;
      }
    | additive_expression PLUS multiplicative_expression
      {
          $$ = new BinaryExpr(BinaryOp::Add, $1, $3);
      }
    | additive_expression MINUS multiplicative_expression
      {
          $$ = new BinaryExpr(BinaryOp::Sub, $1, $3);
      }
    ;

multiplicative_expression
    : unary_expression
      {
          $$ = $1;
      }
    | multiplicative_expression STAR unary_expression
      {
          $$ = new BinaryExpr(BinaryOp::Mul, $1, $3);
      }
    | multiplicative_expression SLASH unary_expression
      {
          $$ = new BinaryExpr(BinaryOp::Div, $1, $3);
      }
    | multiplicative_expression PERCENT unary_expression
      {
          $$ = new BinaryExpr(BinaryOp::Mod, $1, $3);
      }
    ;

unary_expression
    : cast_expression
      {
          $$ = $1;
      }
    | MINUS unary_expression %prec UMINUS
      {
          $$ = new UnaryExpr(UnaryOp::Negate, $2);
      }
    | BANG unary_expression
      {
          $$ = new UnaryExpr(UnaryOp::LogicalNot, $2);
      }
    ;

cast_expression
    : postfix_expression
      {
          $$ = $1;
      }
    | cast_expression AS type_specifier
      {
          $$ = new CastExpr($1, $3);
      }
    ;

postfix_expression
    : primary_expression
      {
          $$ = $1;
      }
    | IDENT LPAREN argument_list_opt RPAREN
      {
          std::string name($1);
          std::free($1);
          $$ = new CallExpr(name, std::move(*$3));
          delete $3;
      }
    ;

argument_list_opt
    : /* empty */
      {
          $$ = new ExprList();
      }
    | argument_list
      {
          $$ = $1;
      }
    ;

argument_list
    : expression
      {
          $$ = new ExprList();
          $$->push_back(ExprPtr($1));
      }
    | argument_list COMMA expression
      {
          $$ = $1;
          $$->push_back(ExprPtr($3));
      }
    ;

primary_expression
    : INT_LITERAL
      {
          $$ = new IntLiteralExpr($1);
      }
    | FLOAT_LITERAL
      {
          $$ = new FloatLiteralExpr($1);
      }
    | TRUE
      {
          $$ = new BoolLiteralExpr(true);
      }
    | FALSE
      {
          $$ = new BoolLiteralExpr(false);
      }
    | IDENT
      {
          std::string name($1);
          std::free($1);
          $$ = new VarExpr(name);
      }
    | LPAREN expression RPAREN
      {
          $$ = $2;
      }
    ;

%%

void yyerror(const char* message) {
    if (g_driver) {
        g_driver->error(std::string("parser error: ") + message);
    }
}
