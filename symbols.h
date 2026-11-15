/*
 * File: symbols.h
 * This file defines the symbol table structure and related functions.
 * It is used to manage labels (symbols) in the assembler, including adding,
 * searching, and updating symbols during the assembly process.
 */
#ifndef SYMBOLS_H
#define SYMBOLS_H

#include "constants.h"

/*
 * Symbol structure
 * Represents a label in the assembler.
 * Each symbol has a name, address in memory, type (code/data/extern/entry),
 * and a pointer to the next symbol in the list.
 */
typedef struct Symbol {
    char name[MAX_SYMBOL_NAME_LENGTH];
    int address;
    int type; 
    struct Symbol *next;
} Symbol;

/*
 * detect_label
 * Checks if a given line starts with a label definition.
 * Input:
 *  line- the current line from the file
 * Output:
 *  Returns non-zero if a label is found, otherwise 0.
 */
int detect_label(char *line);

/*
 * extract_label
 * Extracts the label name from a line and stores it in the given buffer.
 * Input:
 *  line  - the current line
 *  label - buffer to store the extracted label
 * Output:
 *  The label name is copied into the label parameter.
 */
void extract_label(char *line, char *label);


/*
 * get_word
 * Reads the next word from a line.
 * Input:
 *  line - the current line
 *  word - buffer to store the word
 * Output:
 *  Returns a status value indicating success or failure.
 */
int get_word(char *line, char *word);

/*
 * check_colon
 * Checks if a word ends with a colon (used for label definitions).
 * Input:
 *   word - the word to check
 * Output:
 *   Returns non-zero if the word ends with ':', otherwise 0.
 */
int check_colon(char *word);

/*
 * check_label_name
 * Validates if a label name is legal according to the assembler rules.
 * Input:
 *  word - the label name
 * Output:
 *  Returns non-zero if the label is valid, otherwise 0.
 */
int check_label_name(char *word);

/*
 * add_symbol
 * Adds a new symbol to the symbol table.
 * Input:
 *  head- pointer to the symbol table
 *  name- symbol name
 *  address- memory address of the symbol
 *  type- type of symbol (code/data/extern/entry)
 * Output:
 *  The symbol is added to the table.
 */
void add_symbol(Symbol **head, char *name, int address, int type);

/*
 * find_symbol
 * Searches for a symbol in the symbol table by name.
 * Input:
 *   head- symbol table
 *   name- symbol name to search
 * Output:
 *   Returns pointer to the symbol if found, otherwise NULL.
 */
Symbol* find_symbol(Symbol *head,const char *name);

/*
 * label_exists
 * Checks if a symbol already exists in the table.
 * Input:
 *   head- symbol table
 *   name- symbol name
 * Output:
 *   Returns non-zero if the symbol exists, otherwise 0.
 */
int label_exists(Symbol *head, const char *name);

/*
 * free_symbol_table
 * Frees all memory allocated for the symbol table.
 * Input:  head- symbol table
 * Output: All memory is released.
 */
void free_symbol_table(Symbol *head);

/*
 * mark_as_entry
 * Marks a given symbol as an entry symbol.
 * Input:
 *  head- symbol table
 *  name- symbol name
 * Output:
 *  The symbol type is updated to entry.
 */
void mark_as_entry(Symbol *head, const char *name);

/*
 * update_data_symbols
 * Updates the addresses of all data symbols after the first pass.
 * This is needed because data symbols are placed after code in memory.
 * Input:
 *    head- symbol table
 *    IC- final instruction counter
 * Output:
 *    Data symbol addresses are updated accordingly.
 */
void update_data_symbols(Symbol *head, int IC);


#endif
