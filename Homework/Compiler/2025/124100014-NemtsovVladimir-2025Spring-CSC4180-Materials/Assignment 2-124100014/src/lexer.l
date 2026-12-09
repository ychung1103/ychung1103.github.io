%{
/* C/C++ Stuff (headers, declarations, variables, etc.) */
#include <cstdio>
#include <string>
#include <vector>
#include "tokens.hpp"

extern FILE *yyin;
int yyerror (char *s);

int yylex();
%}

integer [0-9]+
id [a-zA-Z][a-zA-Z0-9_]*
comment \/\*([^*]|\*+[^*/])*\*+\/
string \"(.)*\"

%%

"if"        { 
    printf("IF %s\n", yytext); 
    return IF; 
}
"else"      { 
    printf("ELSE %s\n", yytext); 
    return ELSE; 
}
"while"     { 
    printf("WHILE %s\n", yytext); 
    return WHILE; 
}
"for"       { 
    printf("FOR %s\n", yytext); 
    return FOR; 
}
"return"    { 
    printf("RETURN %s\n", yytext); 
    return RETURN; 
}
"int"       { 
    printf("TINT %s\n", yytext); 
    return TINT; 
}
"bool"      { 
    printf("TBOOL %s\n", yytext); 
    return TBOOL; 
}
"string"    { 
    printf("TSTRING %s\n", yytext); 
    return TSTRING; 
}
"new"       { 
    printf("NEW %s\n", yytext); 
    return NEW; 
}
"var"       { 
    printf("VAR %s\n", yytext); 
    return VAR; 
}
"global"    { 
    printf("GLOBAL %s\n", yytext); 
    return GLOBAL; 
}

{integer}   { 
    printf("INTLITERAL %s\n", yytext); 
    return INTLITERAL; 
}
{id}        { 
    printf("ID %s\n", yytext); 
    return ID; 
}
{string}    { 
    printf("STRINGLITERAL %s\n", yytext); 
    return STRINGLITERAL; 
}
{comment}   { /* Ignore comments */ }

"("         { 
    printf("LPAREN %s\n", yytext); 
    return LPAREN; 
}
")"         { 
    printf("RPAREN %s\n", yytext); 
    return RPAREN; 
}
"["         { 
    printf("LBRACKET %s\n", yytext); 
    return LBRACKET; 
}
"]"         { 
    printf("RBRACKET %s\n", yytext); 
    return RBRACKET; 
}
"{"         { 
    printf("LBRACE %s\n", yytext); 
    return LBRACE; 
}
"}"         { 
    printf("RBRACE %s\n", yytext); 
    return RBRACE; 
}
";"         { 
    printf("SEMICOLON %s\n", yytext); 
    return SEMICOLON; 
}
","         { 
    printf("COMMA %s\n", yytext); 
    return COMMA; 
}
"*"         { 
    printf("STAR %s\n", yytext); 
    return STAR; 
}
"+"         { 
    printf("PLUS %s\n", yytext); 
    return PLUS; 
}
"-"         { 
    printf("MINUS %s\n", yytext); 
    return MINUS; 
}
"<<"        { 
    printf("LSHIFT %s\n", yytext); 
    return LSHIFT; 
}
">>"        { 
    printf("RLSHIFT %s\n", yytext); 
    return RLSHIFT; 
}
">>>"       { 
    printf("RASHIFT %s\n", yytext); 
    return RASHIFT; 
}
"<"         { 
    printf("LESS %s\n", yytext); 
    return LESS; 
}
"<="        { 
    printf("LESSEQ %s\n", yytext); 
    return LESSEQ; 
}
">"         { 
    printf("GREAT %s\n", yytext); 
    return GREAT; 
}
">="        { 
    printf("GREATEQ %s\n", yytext); 
    return GREATEQ; 
}
"=="        { 
    printf("EQ %s\n", yytext); 
    return EQ; 
}
"!="        { 
    printf("NEQ %s\n", yytext); 
    return NEQ; 
}
"&"         { 
    printf("LAND %s\n", yytext); 
    return LAND; 
}
"|"         { 
    printf("LOR %s\n", yytext); 
    return LOR; 
}
"[&]"       { 
    printf("BAND %s\n", yytext); 
    return BAND; 
}
"[|]"       { 
    printf("BOR %s\n", yytext); 
    return BOR; 
}
"="         { 
    printf("ASSIGN %s\n", yytext); 
    return ASSIGN; 
}

[ \t\n]+    { /* Ignore whitespace */ }

.           { printf("Unexpected character: %s\n", yytext); }

%%

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    yyin = file;

    while (yylex() != 0);

    fclose(file);

    return 0;
}

int yywrap (void) {return 1;}
