#ifndef AST_H
#define AST_H

// Enumeración para los tipos de nodos del AST
typedef enum {
    NODE_TYPE_STATEMENT_LIST,
    NODE_TYPE_VARIABLE_DECLARATION,
    NODE_TYPE_ASSIGNMENT,
    NODE_TYPE_BINARY_OP,
    NODE_TYPE_LITERAL_INT,
    NODE_TYPE_IDENTIFIER
} NodeType;

// Estructura base para un nodo del AST
typedef struct Node {
    NodeType type;
} Node;

// --- Nodos de Sentencias ---

typedef struct {
    Node node;
    Node** statements;
    int count;
} StatementListNode;

typedef struct {
    Node node;
    char* var_type;
    char* var_name;
    Node* expression; // Expresión de inicialización (puede ser NULL)
} VariableDeclarationNode;

typedef struct {
    Node node;
    char* var_name;
    Node* expression;
} AssignmentNode;

// --- Nodos de Expresiones ---

typedef struct {
    Node node;
    char op; // Operador: '+', '-', '*', '/'
    Node* left;
    Node* right;
} BinaryOpNode;

typedef struct {
    Node node;
    int value;
} LiteralIntNode;

typedef struct {
    Node node;
    char* name;
} IdentifierNode;


// --- Prototipos de funciones para crear nodos ---

Node* create_statement_list_node();
void add_statement_to_list(Node* list_node, Node* statement);
Node* create_variable_declaration_node(char* var_type, char* var_name, Node* expression);
Node* create_assignment_node(char* var_name, Node* expression);
Node* create_binary_op_node(char op, Node* left, Node* right);
Node* create_literal_int_node(int value);
Node* create_identifier_node(char* name);

void print_ast(Node* node, int indent);

#endif // AST_H
