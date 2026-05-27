%option noyywrap nounput noinput yylineno

%{
#include "parser.hpp"
#include <cstdlib>
#include <cstring>
%}

DIGIT      [0-9]
ID         [A-Za-z_][A-Za-z0-9_]*

%%
[ \t\r\n]+                      ;
"//"[^\n]*                      ;
"/*"([^*]|\*+[^*/])*"*/"       ;

"fn"                            return FN;
"let"                           return LET;
"return"                        return RETURN;
"if"                            return IF;
"else"                          return ELSE;
"for"                           return FOR;
"in"                            return IN;
"true"                          return TRUE;
"false"                         return FALSE;
"int"                           return INT_TYPE;
"float"                         return FLOAT_TYPE;
"bool"                          return BOOL_TYPE;
"as"                            return AS;

"->"                            return ARROW;
"..="                           return DOTDOT_EQ;
".."                            return DOTDOT;
"=="                            return EQEQ;
"!="                            return NEQ;
"<="                            return LE;
">="                            return GE;
"&&"                            return ANDAND;
"||"                            return OROR;

{DIGIT}+"."{DIGIT}+([eE][+-]?{DIGIT}+)?  { yylval.fval = std::strtod(yytext, nullptr); return FLOAT_LITERAL; }
{DIGIT}+                                { yylval.ival = std::strtoll(yytext, nullptr, 10); return INT_LITERAL; }
{ID}                                      { yylval.str = ::strdup(yytext); return IDENT; }

"("                             return LPAREN;
")"                             return RPAREN;
"{"                             return LBRACE;
"}"                             return RBRACE;
":"                             return COLON;
","                             return COMMA;
";"                             return SEMICOLON;
"?"                             return QUESTION;
"="                             return ASSIGN;
"+"                             return PLUS;
"-"                             return MINUS;
"*"                             return STAR;
"/"                             return SLASH;
"%"                             return PERCENT;
"!"                             return BANG;
"<"                             return LT;
">"                             return GT;

.                                { if (g_driver) g_driver->error(std::string("unknown character: ") + yytext); return 0; }
%%
