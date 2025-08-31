#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

// Estructura para un símbolo (una variable)
typedef struct Symbol {
    char* name;
    char* type;
    // En el futuro: línea, columna, ámbito, etc.
} Symbol;

// Estructura para la tabla de símbolos
typedef struct SymbolTable {
    Symbol** symbols; // Array de punteros a símbolos
    int count;
} SymbolTable;

// --- Prototipos de funciones ---

SymbolTable* create_symbol_table();
int add_symbol(SymbolTable* table, const char* name, const char* type);
Symbol* lookup_symbol(SymbolTable* table, const char* name);
void free_symbol_table(SymbolTable* table);

#endif // SYMBOL_TABLE_H
