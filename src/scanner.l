%{
#include <stdio.h>
#include <string.h>
#include "ast.h" // Incluir la definición de los nodos del AST
#include "parser.tab.h" // Incluir la cabecera generada por Bison
%}

%%

[[:space:]]+          /* Ignorar espacios en blanco */

"//".*              /* Ignorar comentarios de una línea */

"int"                 { return K_INT; }
"float"               { return K_FLOAT; }
"boolean"             { return K_BOOLEAN; }
"char"                { return K_CHAR; }
"string"              { return K_STRING; }

";"                   { return SEMICOLON; }
"="                   { return EQUALS; }
"+"                   { return PLUS; }
"-"                   { return MINUS; }
"*"                   { return STAR; }
"/"                   { return SLASH; }
"("                   { return LPAREN; }
")"                   { return RPAREN; }

[a-zA-Z_][a-zA-Z0-9_]* { yylval.stringValue = strdup(yytext); return IDENTIFIER; }
[0-9]+                { yylval.intValue = atoi(yytext); return INT_LITERAL; }

.                     { printf("Caracter desconocido: %s\n", yytext); }

%%

int yywrap(void) {
    return 1;
}
