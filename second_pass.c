#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "constants.h"
#include "file_utils.h"
#include "symbols.h"
#include "directives.h"
#include "instruction_utils.h"

/*
 * This function skips white spaces in the line.
 */
static void skip_spaces(char **p){
    while(**p && isspace((unsigned char)**p)) (*p)++;
}

/*
 * This function reads one word from the line.
 */
static void get_word_sp(char **p,char *w){
    int i=0;
    skip_spaces(p);
    while(**p && !isspace((unsigned char)**p) && **p!=',' && i<MAX_WORD_LENGTH-1){
        w[i++]=*(*p)++;
    }
    w[i]='\0';
}

/*
 * This function handles instruction lines.
 */
static int inst(char *inst_name, char *line, Symbol *t, FILE *ob, FILE *ext, int *IC, int ln){
    if (!encode_instruction(inst_name, line, IC, ob, t, ln))
        return FALSE;
    return TRUE;
}

/*
 * This function handles .entry directives.
 */
static int entry(char *line,Symbol *t,FILE *ent,int ln){
    char *p=line, lab[MAX_WORD_LENGTH]="";
    Symbol *s;

    get_word_sp(&p,lab);
    if(!lab[0]){
        printf("Error line %d: missing label after .entry\n",ln);
        return FALSE;
    }
    s=find_symbol(t,lab);
    if (s && s->type == SYMBOL_EXTERN){
    printf("Error line %d: symbol %s cannot be both extern and entry\n", ln, lab);
    return FALSE;
    }
    if(!s){
        printf("Error line %d: undefined label %s\n",ln,lab);
        return FALSE;
    }
    mark_as_entry(t,lab);
    /* write entry symbol to ent file */
    if(ent) fprintf(ent,"%s %04d\n",s->name,s->address);
    return TRUE;
}

/*
 * This function handles one source line
 * during the second pass.
 */
static int h_line(char *line,Symbol *t,FILE *ob,FILE *ent,FILE *ext,int *IC,int ln){
    char *p = line;
    char w[MAX_WORD_LENGTH] = "";
    skip_spaces(&p);
    /* skip comments and empty lines */
    if(*p == ';' || *p == '\0') return TRUE;
    /* skip label if exists */
    if(detect_label(p)){
        char *c = strchr(p, ':');
        if(c) p = c + 1;
        skip_spaces(&p);
    }
    skip_spaces(&p);
    get_word_sp(&p, w);

    if(!w[0]) return TRUE;
    if(strchr(w, ':')) return TRUE;
    if(detect_instruction(w))
            return inst(w, p, t, ob, ext, IC, ln);
    if(detect_directive(w)){
        if(!strcmp(w, ".entry"))
            return entry(p, t, ent, ln);
        return TRUE; /* ignore others */
    }
    return TRUE;
}
/*
 * This function performs the second pass
 * on the source file.
 */
int second_pass(FILE *file,Symbol *t,FILE *ob,FILE *ent,FILE *ext){
    char line[LINE_BUFFER_SIZE];
    int IC=START_ADDRESS; /* instruction counter */
    int ln=0; /* current line number */
    int err=FALSE; /* indicates if errors were found */

    rewind(file);

    while(read_line(file,line)==READ_LINE_OK){
        ln++;

        if(!h_line(line,t,ob,ent,ext,&IC,ln))
            err=TRUE;
    }
    return !err;
}
