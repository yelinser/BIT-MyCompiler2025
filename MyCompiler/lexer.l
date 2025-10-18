%{
#include <stdio.h>
#include <string.h>
#include "parse/parse.h"
%}

%option noyywrap

DIGIT    [0-9]
ID       [A-Za-z_][0-9A-Za-z_]*
WS       [ \t\n]+
 
%%
"int"     { return INT; }
"return"  { return RETURN; }
"main"    { return MAIN; }
"void"    { return VOID; }
"if"      { return IF; }
"else"    { return ELSE; }
"while"   { return WHILE; }
"continue" { return CONTINUE; }
"break"   { return BREAK; }
{ID}      { yylval = Value(strdup(yytext)); return IDENTIFIER; }
{DIGIT}+  { yylval = Value(atoi(yytext)); return NUMBER; }
"="       { return ASSIGN; }
"!"       { return NOT; }
"~"       { return BIT_NOT; }
"+"       { return PLUS; }
"-"       { return MINUS; }  
"*"       { return MULT; }
"/"       { return DIV; }
"%"       { return MOD; }
"<"       { return LT; }
"<="      { return LE; }
">"       { return GT; }
">="      { return GE; }
"=="      { return EQ; }
"!="      { return NE; }
"&"       { return BIT_AND; }
"|"       { return BIT_OR; }
"^"       { return BIT_XOR; }
"&&"      { return LOGICAL_AND; }
"||"      { return LOGICAL_OR; }
";"       { return SEMICOLON; }
"{"       { return LBRACE; }
"}"       { return RBRACE; }
"("       { return LPAREN; }
")"       { return RPAREN; }
","       { return COMMA; }
{WS}      { /* ºöÂÔ¿Õ°× */ }
<<EOF>>   { return TOKEN_EOF; }

%%