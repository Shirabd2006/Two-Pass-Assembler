/*
 * File: second_pass.h
 * This file contains the declaration of the second pass function.
 * The second pass completes the encoding process, handles labels,
 * and writes the final output files.
 */
#ifndef SECOND_PASS_H
#define SECOND_PASS_H

#include <stdio.h>
#include "symbols.h"

/*
 * Function: second_pass
 * Purpose:This function performs the second pass on the source file.
 * It encodes instructions, resolves label addresses,
 * and writes the output to the object, entry, and extern files.
 *
 * Input:
 *   file- the source file after pre assembler stage
 *   symbol_table- linked list that contains all symbols
 *   ob- object file
 *   ent- entry file
 *   ext- extern file
 * Output:
 *   Returns TRUE if the second pass finished successfully,
 *   otherwise returns FALSE.
 */
int second_pass(FILE *file, Symbol *symbol_table, FILE *ob, FILE *ent, FILE *ext);

#endif
