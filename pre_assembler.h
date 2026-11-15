/*
 * File: pre_assembler.h
 * This file contains the declaration of the pre assembler function.
 * The pre assembler handles macro definitions and replaces
 * macro calls with their saved content.
 */
#ifndef PRE_ASSEMBLER_H
#define PRE_ASSEMBLER_H

#include <stdio.h>

/*
 * Function: pre_assembler
 * Purpose: This function performs the pre assembler stage.
 * It reads macros from the source file, saves them,
 * and writes a new file after replacing macro calls.
 * Input:
 *   input - source file to read from
 *   output - output file after macro replacement
 * Output:
 *   Returns TRUE if the pre assembler finished successfully,
 *   otherwise returns FALSE.
 */
int pre_assembler(FILE *input, FILE *output);

#endif
