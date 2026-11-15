/*
 * File: first_pass.h
 * This file defines the interface for the first pass stage of the assembler.
 * In this stage, the program scans the source file, identifies labels,
 * counts instructions and data, and builds the symbol table for later use.
 */

#ifndef FIRST_PASS_H
#define FIRST_PASS_H
#include <stdio.h>
#include "symbols.h"

/*
 * first_pass
 * This is the main function of the first pass stage.
 * The function goes over the input file line by line and processes each line.
 * It detects labels, instructions, and directives, updates the symbol table,
 * and keeps track of instruction and data memory.
 *
 * The goal of this function is to prepare all the information needed
 * for the second pass, without generating final output yet.
 *
 * Input:
 *  fp- pointer to the source file to read
 *  head- pointer to the symbol table (will be updated)
 *  IC- instruction counter (updated during the scan)
 *  DC- data counter (updated during the scan)
 *  data_image- array that stores data values found in the file
 *
 * Output:
 *  Returns non-zero (true) if the process finished without errors.
 *  Returns 0 (false) if errors were found during the pass.
 */
int first_pass(FILE *fp, Symbol **head, int *IC, int *DC, int data_image[]);

#endif
