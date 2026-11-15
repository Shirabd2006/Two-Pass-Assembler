#include <string.h>
#include "directives.h"
#include "constants.h"
/*
 * This function checks if a word is a valid assembler directive.
 * Returns TRUE if the word is a directive, otherwise returns FALSE.
 */
int detect_directive(char *word){
    if(strcmp(word,".data")==0 || strcmp(word,"data")==0) return TRUE;
    if(strcmp(word,".string")==0 || strcmp(word,"string")==0) return TRUE;
    if(strcmp(word,".extern")==0 || strcmp(word,"extern")==0) return TRUE;
    if(strcmp(word,".entry")==0 || strcmp(word,"entry")==0) return TRUE;
    return FALSE;
}
/*
 * This function checks if a directive is a data directive.
 * The function checks only ".data" and ".string".
 * Returns TRUE if it is a data directive, otherwise returns FALSE.
 */
int is_data_directive(const char *word){
    if(!word) return FALSE;
    /* check for supported data directives */
    if(strcmp(word,".data")==0 || strcmp(word,"data")==0) return TRUE;
    if(strcmp(word,".string")==0 || strcmp(word,"string")==0) return TRUE;
    return FALSE;
}
