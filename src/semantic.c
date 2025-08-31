#include <stdio.h>
#include <string.h>
#include "semantic.h"
#include "symbol_table.h"

// Constante para representar un tipo de error
#define ERROR_TYPE "error_type"

static SymbolTable* sym_table;
static int error_count = 0;

// Prototipo de la función recursiva que comprueba y devuelve tipos
static const char* check_and_get_type(Node* node);

int analyze_semantics(Node* ast_root) {
    sym_table = create_symbol_table();
    error_count = 0;
    check_and_get_type(ast_root);
    free_symbol_table(sym_table);
    return error_count;
}

static const char* check_and_get_type(Node* node) {
    if (node == NULL) return "void"; // Un nodo nulo no tiene tipo

    switch (node->type) {
        case NODE_TYPE_STATEMENT_LIST: {
            StatementListNode* list = (StatementListNode*)node;
            for (int i = 0; i < list->count; i++) {
                check_and_get_type(list->statements[i]);
            }
            return "void";
        }
        case NODE_TYPE_VARIABLE_DECLARATION: {
            VariableDeclarationNode* var_decl = (VariableDeclarationNode*)node;
            if (var_decl->expression) {
                const char* expr_type = check_and_get_type(var_decl->expression);
                if (strcmp(expr_type, ERROR_TYPE) != 0 && strcmp(var_decl->var_type, expr_type) != 0) {
                    fprintf(stderr, "Error Semántico: Incompatibilidad de tipos. No se puede inicializar la variable '%s' (tipo %s) con una expresión de tipo %s.\n", var_decl->var_name, var_decl->var_type, expr_type);
                    error_count++;
                }
            }
            if (!add_symbol(sym_table, var_decl->var_name, var_decl->var_type)) {
                fprintf(stderr, "Error Semántico: La variable '%s' ya ha sido declarada.\n", var_decl->var_name);
                error_count++;
            }
            return "void";
        }
        case NODE_TYPE_ASSIGNMENT: {
            AssignmentNode* assign = (AssignmentNode*)node;
            Symbol* symbol = lookup_symbol(sym_table, assign->var_name);
            if (symbol == NULL) {
                fprintf(stderr, "Error Semántico: Intento de asignar a variable no declarada '%s'.\n", assign->var_name);
                error_count++;
                return ERROR_TYPE;
            }
            const char* expr_type = check_and_get_type(assign->expression);
            if (strcmp(expr_type, ERROR_TYPE) != 0 && strcmp(symbol->type, expr_type) != 0) {
                fprintf(stderr, "Error Semántico: Incompatibilidad de tipos. No se puede asignar una expresión de tipo %s a la variable '%s' (tipo %s).\n", expr_type, assign->var_name, symbol->type);
                error_count++;
            }
            return "void";
        }
        case NODE_TYPE_BINARY_OP: {
            BinaryOpNode* op = (BinaryOpNode*)node;
            const char* left_type = check_and_get_type(op->left);
            const char* right_type = check_and_get_type(op->right);

            if (strcmp(left_type, ERROR_TYPE) == 0 || strcmp(right_type, ERROR_TYPE) == 0) {
                return ERROR_TYPE; // Propagar el error
            }

            // Reglas de tipo para operaciones binarias
            if (strcmp(left_type, "int") == 0 && strcmp(right_type, "int") == 0) {
                return "int"; // int + int -> int
            } else if (strcmp(left_type, "string") == 0 && strcmp(right_type, "string") == 0 && op->op == '+') {
                return "string"; // string + string -> string (concatenación)
            }

            fprintf(stderr, "Error Semántico: Operador '%c' no se puede aplicar a operandos de tipo %s y %s.\n", op->op, left_type, right_type);
            error_count++;
            return ERROR_TYPE;
        }
        case NODE_TYPE_IDENTIFIER: {
            IdentifierNode* id = (IdentifierNode*)node;
            Symbol* symbol = lookup_symbol(sym_table, id->name);
            if (symbol == NULL) {
                fprintf(stderr, "Error Semántico: Uso de la variable no declarada '%s'.\n", id->name);
                error_count++;
                return ERROR_TYPE;
            }
            return symbol->type;
        }
        case NODE_TYPE_LITERAL_INT: {
            return "int";
        }
        default:
            return ERROR_TYPE;
    }
}
