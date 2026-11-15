#include <stdio.h>
#include <string.h>
#include "file_utils.h"
#include "constants.h"

/*
 * This function opens an input file for reading.
 * Returns a pointer to the file if successful,
 * otherwise returns NULL.
 */

FILE* open_input_file(const char *file_name){
    FILE *input_file = fopen(file_name, "r");

    if(input_file == NULL){
        fprintf(stderr,"Error: cannot open file %s\n",file_name);
        return NULL;
    }
    return input_file;
}

/*
 * This function removes the remaining characters
 * from a line that is too long.
 */
static void discard_remaining_characters(FILE *input_file){
    int ch;
   /* keep reading until end of line or end of file */
    while((ch = fgetc(input_file)) != '\n' && ch != EOF){}
}

/*
 * This function removes the '\n' character
 * from the end of the line.
 */
static void remove_newline_character(char *line_buffer){
    size_t len = strlen(line_buffer);
    if(len > 0 && line_buffer[len-LAST_CHARACTER] == '\n')
        line_buffer[len-LAST_CHARACTER] = '\0';
}

/*
 * This function reads one line from the file.
 * It checks if the line is too long
 * and removes the newline character if needed.
 */
int read_line(FILE *input_file, char *line_buffer){
    size_t len;
    /* end of file reached */
    if(fgets(line_buffer, LINE_BUFFER_SIZE, input_file) == NULL)
        return READ_LINE_EOF;

    len = strlen(line_buffer);
    /* end of file reached */
    if(len > 0 && line_buffer[len-LAST_CHARACTER] == '\n'){
        remove_newline_character(line_buffer);
        return READ_LINE_OK;
    }
    if (len < LINE_BUFFER_SIZE - 1) {
        return READ_LINE_OK;
    }
    discard_remaining_characters(input_file);
    return READ_LINE_TOO_LONG;
}
