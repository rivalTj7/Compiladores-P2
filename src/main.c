#include <stdio.h>
#include "ast.h"
#include "semantic.h" // Incluir el analizador semántico

// Declaraciones de funciones generadas y variables globales
extern int yyparse();
extern FILE *yyin;
extern Node *ast_root; // Raíz del AST generada por el parser

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <archivo_de_entrada>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error al abrir el archivo");
        return 1;
    }

    yyin = file;
    int parse_result = yyparse();
    fclose(file);

    if (parse_result != 0) {
        printf("\nAnálisis sintáctico fallido.\n");
        return parse_result;
    }

    printf("Análisis sintáctico completado con éxito.\n");
    printf("--- Abstract Syntax Tree ---\n");
    print_ast(ast_root, 0);
    printf("----------------------------\n\n");

    printf("--- Análisis Semántico ---\n");
    int semantic_errors = analyze_semantics(ast_root);
    if (semantic_errors == 0) {
        printf("Análisis semántico completado sin errores.\n");
    } else {
        printf("Se encontraron %d error(es) semántico(s).\n", semantic_errors);
    }

    // Aquí liberaremos la memoria del AST en el futuro

    return semantic_errors > 0 ? 1 : 0;
}
