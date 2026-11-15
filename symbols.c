#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "symbols.h"
#include "constants.h"

/*
 * This function reads the first word from a line.
 */
int get_word(char *line, char *word){
    return sscanf(line, WORD_SCAN_FORMAT, word) == TRUE;
}

/*
 * This function checks if a word ends with ':'.
 * If it does, the ':' is removed from the word.
 */
int check_colon(char *word){
    int len = strlen(word);
    if(len == 0 || word[len-LAST_CHARACTER] != ':')
        return LABEL_NOT_FOUND;

    word[len-LAST_CHARACTER] = '\0';
    return LABEL_FOUND;
}

/*
 * This function checks if a label name is legal.
 * A label must start with a letter and contain
 * only letters and digits.
 */
int check_label_name(char *word){
    int i;
    if(!isalpha(word[0]))
        return LABEL_NOT_FOUND;

    for(i = 1; word[i]; i++){
        if(!isalnum(word[i]))
            return LABEL_NOT_FOUND;
    }
    return LABEL_FOUND;
}

/*
 * This function checks if a line starts with a label.
 */
int detect_label(char *line){
    char word[MAX_NAME_LENGTH];

    if(!get_word(line, word))
        return LABEL_NOT_FOUND;
    if(!check_colon(word))
        return LABEL_NOT_FOUND;
    if(!check_label_name(word))
        return LABEL_NOT_FOUND;
    return LABEL_FOUND;
}

/*
 * This function extracts the label name from a line.
 */
void extract_label(char *line, char *label){
    sscanf(line, LABEL_SCAN_FORMAT, label);
}


/*
 * This function adds a new symbol to the symbol table.
 */
void add_symbol(Symbol **head, char *name, int address, int type)
{
    Symbol *new_symbol = (Symbol *)malloc(sizeof(Symbol));
    if(new_symbol== NULL) {
        printf("Error: Memory allocation failed!\n");
        exit(MEMORY_ERROR);
    }
    strcpy(new_symbol->name, name);
    new_symbol->address = address;
    new_symbol->type = type;
    new_symbol->next = *head;
    *head = new_symbol;
}

/*
 * This function searches for a symbol
 * in the symbol table.
 */

Symbol* find_symbol(Symbol *head,const char *name)
{
    while(head != NULL){
        if(strcmp(head->name, name)== 0)
            return head;
        head= head->next;
    }
    return NULL;
}


/*
 * This function checks if a label already exists
 * in the symbol table.
 */
int label_exists(Symbol *head, const char *name)
{
    if (find_symbol(head, name) != NULL)
        return LABEL_FOUND;
    return LABEL_NOT_FOUND;
}

/*
 * This function frees the symbol table from memory.
 */
void free_symbol_table(Symbol *head)
{
    while (head) {
        Symbol *temp = head;
        head = head->next;
        free(temp);
    }
}

/*
 * This function marks a symbol as entry.
 */
void mark_as_entry(Symbol *head, const char *name){
    Symbol *s = find_symbol(head, name);
    if(s) s->type = SYMBOL_ENTRY;
}

/*
 * This function updates the addresses
 * of all data symbols after the first pass.
 */
void update_data_symbols(Symbol *head, int IC){
    while(head){
        if(head->type == SYMBOL_DATA)
            head->address += IC;
        head = head->next;
    }
}
