/*
 * File: directives.h
 * This file contains declarations of functions that handle assembler directives.
 * It is used to identify and check directive commands like .data, .string, etc.
 */
#ifndef DIRECTIVES_H
#define DIRECTIVES_H

/*
 * detect_directive
 * This function checks whether a given word is a directive in the assembler language.
 * It is used during parsing to decide if the current word should be handled
 * as a directive and not as a regular instruction or label.
 * Input: word - string to check
 * Output: returns non-zero if it is a directive, otherwise 0
 */
int detect_directive(char *word);

/*
 * is_data_directive
 * This function checks if the given directive belongs to data directives,
 * such as .data or .string. This is important because these directives
 * require special handling for storing values in memory.
 * Input: word - a string representing the directive
 * Output: Returns non-zero (true) if the directive is related to data,
 * otherwise returns 0 (false).
 */
int is_data_directive(const char *word);

#endif
