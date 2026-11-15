#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "constants.h"
#include "file_utils.h"
#include "directives.h"
#include "pre_assembler.h"
#include "instruction_utils.h"

/*
 * Structure that represents a macro.
 */
typedef struct Macro{
    char name[MAX_WORD_LENGTH];
    char content[MAX_MACRO_CONTENT_LENGTH];
    struct Macro *next;
} Macro;


static int is_macro_start(char*,char*);
static int is_macro_end(char*);
static int is_reserved(char*);
static int is_register(char*);
static Macro *find_macro(Macro*,char*);
static int add_macro(Macro**,char*,char*);
static void free_macros(Macro*);

static int read_error(int,int,Macro*);
static int inside_macro(char*,char*,char*,Macro**,int*,int);
static int macro_start(char*,char*,char*,int*);
static void regular_line(char*,Macro*,FILE*);
static int process_line(FILE*, FILE*, char*, char*, Macro**, int*, int*);


/*
 * This function runs the pre assembler stage.
 * It saves macros and writes the file after replacing macro calls.
 */
int pre_assembler(FILE *input, FILE *output){
    char macro_name[MAX_WORD_LENGTH] = "";
    char macro_content[MAX_MACRO_CONTENT_LENGTH] = "";
    int inside = FALSE, line_num = 0, status;
    int error_flag = FALSE;
    Macro *list = NULL; /* list of macros that were already saved */

    while((status = process_line(input, output,
                                 macro_name, macro_content,
                                 &list, &inside, &line_num)) != READ_LINE_EOF){

        if(status == FALSE){
            error_flag = TRUE;
        }
    }
    /* a macro started but did not end with mcroend */
    if(inside){
        printf("Error: macro %s not closed\n", macro_name);
        error_flag = TRUE;
    }
    free_macros(list);
    return !error_flag;
}

/*
 * This function reads and handles one line from the input file.
 */
static int process_line(FILE *input, FILE *output,
    char *macro_name, char *macro_content, Macro **list, int *inside, int *line_num){
    char line[LINE_BUFFER_SIZE];
    int result = read_line(input, line);
    int res;

    if(result == READ_LINE_EOF)
        return READ_LINE_EOF;
    (*line_num)++;
    if(read_error(result, *line_num, *list))
        return FALSE;
    /* if we are inside a macro, this line belongs to the macro content */
    if(*inside){
        if(!inside_macro(line, macro_name, macro_content,list, inside, *line_num))
            return FALSE;
        return TRUE;
    }
    res = macro_start(line, macro_name, macro_content, inside);
    if(res == MACRO_ERROR)
        return FALSE;
    if(res == MACRO_START)
        return TRUE;
    regular_line(line, *list, output);
    return TRUE;
}

/*
 * This function handles errors from read_line.
 */
static int read_error(int result,int line_num,Macro *list){
    if(result == READ_LINE_TOO_LONG){
        printf("Error in line %d: line too long\n", line_num);
        return TRUE;
    }
    return FALSE;
}

/*
 * This function handles a line that appears inside a macro.
 */
static int inside_macro(char *line, char *name, char *content, Macro **list,int *inside,int line_num){

/* macro inside another macro is not allowed */
    if(is_macro_start(line, name)){
        printf("Error in line %d: nested macro not allowed\n", line_num);
        return FALSE;
    }
    /* mcroend means the macro definition is complete */
    if(is_macro_end(line)){
        if(!add_macro(list,name,content))
            return FALSE;

        *inside = FALSE;
        content[0] = '\0';
        return TRUE;
    }
    /* check that adding this line will not pass the content limit */
    if(strlen(content)+strlen(line)+1 >= MAX_MACRO_CONTENT_LENGTH){
        printf("Error in line %d: macro too long\n", line_num);
        return FALSE;
    }
    strcat(content,line);
    strcat(content,"\n");
    return TRUE;
}

/*
 * This function checks if a line starts a macro definition.
 */
static int macro_start(char *line,char *name,
                              char *content,int *inside){

    if(is_macro_start(line,name)){
        if(name[0] == '\0')  
            return -1;

        *inside = TRUE;
        content[0] = '\0'; /* start a new empty macro content */
        return TRUE;
    }
    return FALSE;
}

/*
 * This function handles a regular line outside a macro.
 */
static void regular_line(char *line,Macro *list,FILE *output){
    char word[MAX_WORD_LENGTH] = "";
    Macro *m;

    sscanf(line,"%s",word);
    /* line that starts with a label is copied as it is */
    if(strchr(word, ':') != NULL){
        fprintf(output,"%s\n",line);
        return;
    }
    m = find_macro(list,word);
    if(m){
       /* replace macro name with its saved content */
       fputs(m->content,output);
    }
    else{
        fprintf(output,"%s\n",line);
    }
}

/*
 * This function checks if a line starts with mcro.
 */
static int is_macro_start(char *line,char *name){
    char w1[MAX_WORD_LENGTH]="",w2[MAX_WORD_LENGTH]="",extra[MAX_WORD_LENGTH]="";

    /* read the command, macro name, and possible extra word */
    sscanf(line,"%s %s %s",w1,w2,extra);

    if(strcmp(w1,"mcro")!=0) return FALSE;
    if(w2[0]=='\0'){
        printf("Error: macro name missing\n");
        return TRUE;
    }
    if(extra[0]!='\0'){
        printf("Error: extra text after macro name\n");
        return TRUE;
    }
    if(is_reserved(w2)){
        printf("Error: invalid macro name %s\n",w2);
        name[0] = '\0';
        return FALSE;
    }
    strcpy(name,w2);
    return TRUE;
}

/*
 * This function checks if a line is mcroend.
 */
static int is_macro_end(char *line){
    char w1[MAX_WORD_LENGTH]="",extra[MAX_WORD_LENGTH]="";

    /* read mcroend and possible extra word */
    sscanf(line,"%s %s",w1,extra);

    if(strcmp(w1,"mcroend")!=0) return FALSE;

    if(extra[0]!='\0'){
        printf("Error: extra text after mcroend\n");
        return FALSE;
    }

    return TRUE;
}


/*
 * This function checks if a word is reserved.
 */
static int is_reserved(char *word){
    if(detect_instruction(word)) return TRUE;
    if(is_data_directive(word)) return TRUE;
    if(is_register(word)) return TRUE;
    return FALSE;
}

/*
 * This function checks if a word is a register name.
 */
static int is_register(char *word){
    if(strcmp(word,"r0")==0) return TRUE;
    if(strcmp(word,"r1")==0) return TRUE;
    if(strcmp(word,"r2")==0) return TRUE;
    if(strcmp(word,"r3")==0) return TRUE;
    if(strcmp(word,"r4")==0) return TRUE;
    if(strcmp(word,"r5")==0) return TRUE;
    if(strcmp(word,"r6")==0) return TRUE;
    if(strcmp(word,"r7")==0) return TRUE;
    return FALSE;
}

/*
 * This function searches for a macro in the macro list.
 */
static Macro *find_macro(Macro *head,char *name){
    while(head){
        if(strcmp(head->name,name)==0) return head;
        head=head->next;
    }
    return NULL;
}

/*
 * This function adds a new macro to the macro list.
 */
static int add_macro(Macro **head,char *name,char *content){
    Macro *m;

    /* macro names must be unique */
    if(find_macro(*head,name)){
        printf("Error: macro %s exists\n",name);
        return FALSE;
    }
    m=(Macro *)malloc(sizeof(Macro));
    if(!m){
        printf("Error: memory allocation failed\n");
        return FALSE;
    }
    strcpy(m->name,name);
    strcpy(m->content,content);
    /* add new macro to the beginning of the list */
    m->next=*head;
    *head=m;

    return TRUE;
}

/*
 * This function frees the macro list from memory.
 */
static void free_macros(Macro *head){
    while(head){
        Macro *t=head;
        head=head->next;
        free(t);
    }
}
