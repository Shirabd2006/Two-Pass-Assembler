/*
 * File: instruction_utils.h
 * This file contains functions related to assembler instructions.
 * The functions are used to identify instructions,
 * encode them, and get their opcode and funct values.
 */
#ifndef INSTRUCTION_UTILS_H
#define INSTRUCTION_UTILS_H
#include "symbols.h"
#include <stdio.h>
/*
 * Function: detect_instruction
 * Purpose: This function checks if a word is a valid assembler instruction.
 * Input: word - a word from the source file
 * Output: Returns TRUE if the word is an instruction,
 * otherwise returns FALSE.
 */
int detect_instruction(char *word);

/*
 * Function: encode_instruction
 * Purpose:This function encodes an instruction line into machine words
 * and writes the result to the object file.
 * Input:
 *    line - instruction line from the source file
 *    address - current instruction counter
 *    output - object output file
 * Output:
 *    The encoded instruction is written to the output file.
 */
int encode_instruction(const char *inst, const char *line, int *address, FILE *output, Symbol *t, int ln);

/*
 * Function: get_opcode
 * Purpose: This function returns the opcode value
 * of an assembler instruction.
 * Input: instruction - instruction name
 * Output: Returns the opcode value of the instruction.
 */
int get_opcode(const char *instruction);

/*
 * Function: get_funct
 * Purpose: This function returns the funct value
 * of an assembler instruction.
 * Input: instruction - instruction name
 * Output: Returns the funct value of the instruction.
 */
int get_funct(const char *instruction);

#endif
