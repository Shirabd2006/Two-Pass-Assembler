/*
 * File: file_utils.h
 * This file contains function declarations for basic file operations.
 * It is used to handle opening files and reading lines from input files
 * during the assembler process.
 */

#ifndef FILE_UTILS_H
#define FILE_UTILS_H
#include <stdio.h>

/*
 * open_input_file
 * This function opens a file for reading based on the given file name.
 * It is mainly used to access source files (.as/.am) before processing.
 * If the file cannot be opened, the function returns NULL.
 * Input: file_name- name of the file to open
 * Output: Returns a pointer to FILE if successful, otherwise NULL.
 */
FILE* open_input_file(const char *file_name);

/*
 * read_line
 * This function reads a single line from the given file into a buffer.
 * It is used to go over the file line by line during the assembler passes.
 * The function helps detect end of file and control the reading process.
 * Input:
 *  input_file  - pointer to the file being read
 *  line_buffer - buffer to store the line content
 * Output:
 *  Returns a status value that indicates if a line was read successfully
 *  or if the end of file was reached.
 */
int read_line(FILE *input_file, char *line_buffer);

#endif
