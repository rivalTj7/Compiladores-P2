#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"

// La función principal que inicia el análisis semántico.
// Devuelve el número de errores encontrados.
int analyze_semantics(Node* ast_root);

#endif // SEMANTIC_H