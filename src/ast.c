#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

// --- Implementación de funciones para crear nodos ---

Node* create_statement_list_node() {
    StatementListNode* list_node = malloc(sizeof(StatementListNode));
    list_node->node.type = NODE_TYPE_STATEMENT_LIST;
    list_node->statements = NULL;
    list_node->count = 0;
    return (Node*)list_node;
}

void add_statement_to_list(Node* list_node, Node* statement) {
    StatementListNode* list = (StatementListNode*)list_node;
    list->count++;
    list->statements = realloc(list->statements, list->count * sizeof(Node*));
    list->statements[list->count - 1] = statement;
}

Node* create_variable_declaration_node(char* var_type, char* var_name, Node* expression) {
    VariableDeclarationNode* var_node = malloc(sizeof(VariableDeclarationNode));
    var_node->node.type = NODE_TYPE_VARIABLE_DECLARATION;
    var_node->var_type = strdup(var_type);
    var_node->var_name = strdup(var_name);
    var_node->expression = expression;
    return (Node*)var_node;
}

Node* create_assignment_node(char* var_name, Node* expression) {
    AssignmentNode* assign_node = malloc(sizeof(AssignmentNode));
    assign_node->node.type = NODE_TYPE_ASSIGNMENT;
    assign_node->var_name = strdup(var_name);
    assign_node->expression = expression;
    return (Node*)assign_node;
}

Node* create_binary_op_node(char op, Node* left, Node* right) {
    BinaryOpNode* op_node = malloc(sizeof(BinaryOpNode));
    op_node->node.type = NODE_TYPE_BINARY_OP;
    op_node->op = op;
    op_node->left = left;
    op_node->right = right;
    return (Node*)op_node;
}

Node* create_literal_int_node(int value) {
    LiteralIntNode* literal_node = malloc(sizeof(LiteralIntNode));
    literal_node->node.type = NODE_TYPE_LITERAL_INT;
    literal_node->value = value;
    return (Node*)literal_node;
}

Node* create_literal_string_node(char* value) {
    LiteralStringNode* literal_node = malloc(sizeof(LiteralStringNode));
    literal_node->node.type = NODE_TYPE_LITERAL_STRING;
    literal_node->value = strdup(value);
    return (Node*)literal_node;
}

Node* create_identifier_node(char* name) {
    IdentifierNode* id_node = malloc(sizeof(IdentifierNode));
    id_node->node.type = NODE_TYPE_IDENTIFIER;
    id_node->name = strdup(name);
    return (Node*)id_node;
}

// --- Implementación de la función para imprimir el AST ---

void print_ast(Node* node, int indent) {
    if (node == NULL) return;

    for (int i = 0; i < indent; i++) printf("  ");

    switch (node->type) {
        case NODE_TYPE_STATEMENT_LIST: {
            StatementListNode* list = (StatementListNode*)node;
            printf("Program:\n");
            for (int i = 0; i < list->count; i++) {
                print_ast(list->statements[i], indent + 1);
            }
            break;
        }
        case NODE_TYPE_VARIABLE_DECLARATION: {
            VariableDeclarationNode* var = (VariableDeclarationNode*)node;
            printf("VarDecl: %s %s\n", var->var_type, var->var_name);
            if (var->expression) {
                print_ast(var->expression, indent + 2);
            }
            break;
        }
        case NODE_TYPE_ASSIGNMENT: {
            AssignmentNode* assign = (AssignmentNode*)node;
            printf("Assign: %s\n", assign->var_name);
            print_ast(assign->expression, indent + 1);
            break;
        }
        case NODE_TYPE_BINARY_OP: {
            BinaryOpNode* op = (BinaryOpNode*)node;
            printf("BinaryOp: %c\n", op->op);
            print_ast(op->left, indent + 1);
            print_ast(op->right, indent + 1);
            break;
        }
        case NODE_TYPE_LITERAL_INT: {
            LiteralIntNode* literal = (LiteralIntNode*)node;
            printf("Int: %d\n", literal->value);
            break;
        }
        case NODE_TYPE_LITERAL_STRING: {
            LiteralStringNode* literal = (LiteralStringNode*)node;
            printf("String: \"%s\"\n", literal->value);
            break;
        }
        case NODE_TYPE_IDENTIFIER: {
            IdentifierNode* id = (IdentifierNode*)node;
            printf("Identifier: %s\n", id->name);
            break;
        }
        default:
            printf("Nodo desconocido\n");
            break;
    }
}