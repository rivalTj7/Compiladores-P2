#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "symbol_table.h"

SymbolTable* create_symbol_table() {
    SymbolTable* table = malloc(sizeof(SymbolTable));
    table->symbols = NULL;
    table->count = 0;
    return table;
}

// Añade un símbolo a la tabla. Devuelve 1 si tiene éxito, 0 si el símbolo ya existe.
int add_symbol(SymbolTable* table, const char* name, const char* type) {
    // Primero, verificar si el símbolo ya existe
    if (lookup_symbol(table, name) != NULL) {
        return 0; // Error: Símbolo ya existe
    }

    // Crear y añadir el nuevo símbolo
    Symbol* new_symbol = malloc(sizeof(Symbol));
    new_symbol->name = strdup(name);
    new_symbol->type = strdup(type);

    table->count++;
    table->symbols = realloc(table->symbols, table->count * sizeof(Symbol*));
    table->symbols[table->count - 1] = new_symbol;
    return 1;
}

// Busca un símbolo por su nombre. Devuelve el símbolo si lo encuentra, NULL si no.
Symbol* lookup_symbol(SymbolTable* table, const char* name) {
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->symbols[i]->name, name) == 0) {
            return table->symbols[i];
        }
    }
    return NULL;
}

// Libera la memoria de la tabla de símbolos
void free_symbol_table(SymbolTable* table) {
    for (int i = 0; i < table->count; i++) {
        free(table->symbols[i]->name);
        free(table->symbols[i]->type);
        free(table->symbols[i]);
    }
    free(table->symbols);
    free(table);
}
