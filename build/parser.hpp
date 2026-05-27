/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_MNT_D_LABS_KURSOVIK_KUZNETSOV_BUILD_PARSER_HPP_INCLUDED
# define YY_YY_MNT_D_LABS_KURSOVIK_KUZNETSOV_BUILD_PARSER_HPP_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 17 "/mnt/d/Labs/Kursovik_Kuznetsov/src/parser.y"

#include "ast.hpp"
#include "driver.hpp"

#line 54 "/mnt/d/Labs/Kursovik_Kuznetsov/build/parser.hpp"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    FN = 258,                      /* "fn"  */
    LET = 259,                     /* "let"  */
    RETURN = 260,                  /* "return"  */
    IF = 261,                      /* "if"  */
    ELSE = 262,                    /* "else"  */
    FOR = 263,                     /* "for"  */
    IN = 264,                      /* "in"  */
    TRUE = 265,                    /* "true"  */
    FALSE = 266,                   /* "false"  */
    INT_TYPE = 267,                /* "int"  */
    FLOAT_TYPE = 268,              /* "float"  */
    BOOL_TYPE = 269,               /* "bool"  */
    AS = 270,                      /* "as"  */
    ARROW = 271,                   /* "->"  */
    DOTDOT = 272,                  /* ".."  */
    DOTDOT_EQ = 273,               /* "..="  */
    EQEQ = 274,                    /* "=="  */
    NEQ = 275,                     /* "!="  */
    LE = 276,                      /* "<="  */
    GE = 277,                      /* ">="  */
    ANDAND = 278,                  /* "&&"  */
    OROR = 279,                    /* "||"  */
    IDENT = 280,                   /* IDENT  */
    INT_LITERAL = 281,             /* INT_LITERAL  */
    FLOAT_LITERAL = 282,           /* FLOAT_LITERAL  */
    LPAREN = 283,                  /* "("  */
    RPAREN = 284,                  /* ")"  */
    LBRACE = 285,                  /* "{"  */
    RBRACE = 286,                  /* "}"  */
    COLON = 287,                   /* ":"  */
    COMMA = 288,                   /* ","  */
    SEMICOLON = 289,               /* ";"  */
    QUESTION = 290,                /* "?"  */
    ASSIGN = 291,                  /* "="  */
    PLUS = 292,                    /* "+"  */
    MINUS = 293,                   /* "-"  */
    STAR = 294,                    /* "*"  */
    SLASH = 295,                   /* "/"  */
    PERCENT = 296,                 /* "%"  */
    BANG = 297,                    /* "!"  */
    LT = 298,                      /* "<"  */
    GT = 299,                      /* ">"  */
    UMINUS = 300                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 22 "/mnt/d/Labs/Kursovik_Kuznetsov/src/parser.y"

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

#line 133 "/mnt/d/Labs/Kursovik_Kuznetsov/build/parser.hpp"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_MNT_D_LABS_KURSOVIK_KUZNETSOV_BUILD_PARSER_HPP_INCLUDED  */
