%{
#include <stdio.h>
#include <string.h>
#include "ast.h"

void yyerror(const char *s);
int yylex();

Node *ast_root = NULL;

%}

/* --- Declaraciones de Bison --- */

%union {
    char* stringValue;
    int intValue;
    Node* node;
}

// Tokens
%token <stringValue> IDENTIFIER
%token <intValue> INT_LITERAL
%token K_INT K_FLOAT K_BOOLEAN K_CHAR K_STRING
%token SEMICOLON EQUALS PLUS MINUS STAR SLASH LPAREN RPAREN

// Precedencia y asociatividad de operadores (de menor a mayor)
%left PLUS MINUS
%left STAR SLASH

// No-terminales
%type <node> program statement declaration variable_declaration assignment
%type <node> expression term factor
%type <stringValue> type

/* --- Reglas de la Gramática --- */
%%

program:
    /* un programa vacío */ 
    { $$ = create_statement_list_node(); ast_root = $$; }
    | program statement 
    { add_statement_to_list($1, $2); $$ = $1; }
    ;

statement:
    declaration { $$ = $1; }
    | assignment { $$ = $1; }
    ;

declaration:
    variable_declaration { $$ = $1; }
    ;

variable_declaration:
    type IDENTIFIER SEMICOLON
    { $$ = create_variable_declaration_node($1, $2, NULL); }
    | type IDENTIFIER EQUALS expression SEMICOLON
    { $$ = create_variable_declaration_node($1, $2, $4); }
    ;

assignment:
    IDENTIFIER EQUALS expression SEMICOLON
    { $$ = create_assignment_node($1, $3); }
    ;

expression:
    expression PLUS term { $$ = create_binary_op_node('+', $1, $3); }
    | expression MINUS term { $$ = create_binary_op_node('-', $1, $3); }
    | term { $$ = $1; }
    ;

term:
    term STAR factor { $$ = create_binary_op_node('*', $1, $3); }
    | term SLASH factor { $$ = create_binary_op_node('/', $1, $3); }
    | factor { $$ = $1; }
    ;

factor:
    INT_LITERAL { create_literal_int_node($1) }
    | IDENTIFIER { create_identifier_node($1) }
    | LPAREN expression RPAREN { $2 }
    ;

type:
    K_INT { $$ = "int"; }
    | K_FLOAT { $$ = "float"; }
    | K_BOOLEAN { $$ = "boolean"; }
    | K_CHAR { $$ = "char"; }
    | K_STRING { $$ = "string"; }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error de sintaxis: %s\n", s);
}