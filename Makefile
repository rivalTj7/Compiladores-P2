# Makefile para el Intérprete de JavaLang

# Compilador y banderas
CC = gcc
CFLAGS = -g -I$(BUILDDIR) -I$(SRCDIR) `pkg-config --cflags gtk+-3.0`
LDFLAGS = `pkg-config --libs gtk+-3.0`

# Herramientas
FLEX = flex
BISON = bison -d

# Directorios
SRCDIR = src
BUILDDIR = build

# Archivos fuente
MAIN_SRC = $(SRCDIR)/main.c
LEXER_SRC = $(SRCDIR)/scanner.l
PARSER_SRC = $(SRCDIR)/parser.y
AST_SRC = $(SRCDIR)/ast.c
SEMANTIC_SRC = $(SRCDIR)/semantic.c
SYMBOL_TABLE_SRC = $(SRCDIR)/symbol_table.c

# Archivos objeto
MAIN_OBJ = $(BUILDDIR)/main.o
LEXER_OBJ = $(BUILDDIR)/lexer.yy.o
PARSER_OBJ = $(BUILDDIR)/parser.tab.o
AST_OBJ = $(BUILDDIR)/ast.o
SEMANTIC_OBJ = $(BUILDDIR)/semantic.o
SYMBOL_TABLE_OBJ = $(BUILDDIR)/symbol_table.o

# Archivos generados
LEXER_GEN_C = $(BUILDDIR)/lexer.yy.c
PARSER_GEN_C = $(BUILDDIR)/parser.tab.c
PARSER_GEN_H = $(BUILDDIR)/parser.tab.h

# Lista de todos los objetos
OBJS = $(MAIN_OBJ) $(PARSER_OBJ) $(LEXER_OBJ) $(AST_OBJ) $(SEMANTIC_OBJ) $(SYMBOL_TABLE_OBJ)

# Ejecutable
TARGET = $(BUILDDIR)/interpreter

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# Reglas de compilación individuales
$(MAIN_OBJ): $(MAIN_SRC)
	$(CC) $(CFLAGS) -c $< -o $@

$(AST_OBJ): $(AST_SRC)
	$(CC) $(CFLAGS) -c $< -o $@

$(SEMANTIC_OBJ): $(SEMANTIC_SRC)
	$(CC) $(CFLAGS) -c $< -o $@

$(SYMBOL_TABLE_OBJ): $(SYMBOL_TABLE_SRC)
	$(CC) $(CFLAGS) -c $< -o $@

$(PARSER_OBJ): $(PARSER_GEN_C)
	$(CC) $(CFLAGS) -c $< -o $@

$(LEXER_OBJ): $(LEXER_GEN_C)
	$(CC) $(CFLAGS) -c $< -o $@

# Reglas de generación
$(LEXER_GEN_C): $(LEXER_SRC) $(PARSER_GEN_H)
	$(FLEX) -o $@ $<

$(PARSER_GEN_C) $(PARSER_GEN_H): $(PARSER_SRC)
	$(BISON) -o $(PARSER_GEN_C) $<

clean:
	rm -rf $(BUILDDIR)/*