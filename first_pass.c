#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "constants.h"
#include "first_pass.h"
#include "directives.h"
#include "instruction_utils.h"
#include "file_utils.h"
#include "symbols.h"

static int empty(char *l);
static void skip(char **p);
static void word(char **p, char *w);
static void skip_label(char **p);
static int reserved(const char *w);
static int valid_label(char *l, Symbol *h, int ln);
static int addr_type(const char *o);
static void read_operands(char *p,char *o1,char *o2);
static int ins_words(char *l);
static int encode_data_values(char *line,int data_image[],int *DC);
static int encode_string_values(char *line,int data_image[],int *DC);
static int is_valid_12bit(long value);
static int add_label_if_needed(Symbol **head,char *lab,int has,int val,int type,int ln);
static int data(char *line,Symbol **head,char *lab,int has,int *DC,int data_image[],int ln);
static int string(char *line,Symbol **head,char *lab,int has,int *DC,int data_image[],int ln);
static int h_extern(char **p,Symbol **head,int has,int ln);
static int instruction(char *p,char *w,char *lab,int has,Symbol **head,int *IC,int ln);
static int directive(char *w,char *line,char **p,Symbol **head,char *lab,int has,int *DC,int data_image[],int ln);
static int h_line(char *line,Symbol **head,int *IC,int *DC,int data_image[],int ln);

/*
 * This function checks if a line is empty or a comment line.
 */
static int empty(char *l){
    while (*l && isspace((unsigned char)*l))
        l++;
    return (*l == ';' || *l == '\0');
}

static void skip_spaces(char **p){
    while (**p && isspace((unsigned char)**p))
        (*p)++;
}
/*
 * This function skips white spaces in the line.
 */
static void skip(char **p){
    while (**p && isspace((unsigned char)**p))
        (*p)++;
}

/*
 * This function reads one word from the line.
 */
static void word(char **p,char *w){
    int i = 0;
    skip(p);
    while (**p && !isspace((unsigned char)**p) && **p != ',' && i < MAX_WORD_LENGTH - 1)
        w[i++] = *(*p)++;
    w[i] = '\0';
}

/*
 * This function skips the label part in the line.
 */
static void skip_label(char **p){
    while (**p && **p != ':')
        (*p)++;
    if (**p == ':')
        (*p)++;
}


static int is_valid_12bit(long value){
    return value >= MIN_12_BIT && value <= MAX_12_BIT;
}
/*
 * This function checks if a word is reserved.
 * Reserved words are instructions, directives and registers.
 */
static int reserved(const char *w){
    return detect_instruction((char *)w) ||
           detect_directive((char *)w) ||
           (strlen(w) == 2 && w[0] == 'r' && w[1] >= '0' && w[1] <= '7');
}

/*
 * This function checks if a label is valid.
 * It checks for reserved names and duplicate labels.
 */
static int valid_label(char *l,Symbol *h,int ln){
    if (reserved(l)) {
        printf("Error line %d: reserved label\n", ln);
        return FALSE;
    }
    if (label_exists(h, l)) {
        printf("Error line %d: duplicate label %s\n", ln, l);
        return FALSE;
    }
    return TRUE;
}

/*
 * This function returns the addressing type of an operand.
 */
static int addr_type(const char *o){
    if (!o || !o[0]) return INVALID_VALUE;
    if (o[0] == '#') return ADDRESS_IMMEDIATE;
    if (o[0] == '%') return ADDRESS_RELATIVE;
    if (strlen(o) == 2 && o[0] == 'r' && o[1] >= '0' && o[1] <= '7')
        return ADDRESS_REGISTER;
    return ADDRESS_DIRECT;
}

/*
 * This function reads up to two operands from the line.
 */
static void read_operands(char *p,char *o1,char *o2){
    char *c;

    skip(&p);
    /* no operands were found */
    if (!*p) return;

    c = strchr(p, ',');
    if (c) /* read first operand until comma, then read second operand */
        sscanf(p, "%30[^,],%30s", o1, o2);
    else /* read only one operand */
        sscanf(p, "%30s", o1);
}


/*
 * This function calculates how many memory words
 * an instruction needs.
 */
static int ins_words(char *l){
    char ins[MAX_WORD_LENGTH] = "";
    char o1[MAX_WORD_LENGTH] = "";
    char o2[MAX_WORD_LENGTH] = "";
    char *p = l;
    int t1, t2;

    word(&p, ins);  /* read the instruction name */
    read_operands(p, o1, o2);

    if (!o1[0]) return NO_OPERANDS; /* instruction with no operands */
    if (!o2[0]) return ONE_OPERAND; /* instruction with one operand */

    t1 = addr_type(o1);
    t2 = addr_type(o2);

    if (t1 == ADDRESS_REGISTER && t2 == ADDRESS_REGISTER)
        return  TWO_OPERANDS;
    return  TWO_OPERANDS;
}


/*
 * This function reads one number from a .data line
 * and stores it in the data image.
 */
static int read_data_item(char **p,int data_image[],int *DC){
    char *end;
    long num;

    skip(p);
    /* end of .data values */
    if (!**p) return DATA_DONE;

    num = strtol(*p, &end, 10);
    /* no valid number was found */
    if (*p == end) return FALSE;

    if (!is_valid_12bit(num))
    return FALSE;
    
    data_image[*DC] = (int)num;
    (*DC)++;
    *p = end;
    skip(p);
    /* skip comma between values */
    if (**p == ',') {
        (*p)++;
        return TRUE;
    }
    if (**p == '\0' || **p == '\n') {
        return DATA_DONE;
    }
    return FALSE;
}

/*
 * This function encodes numbers from a .data directive.
 */
static int encode_data_values(char *line,int data_image[],int *DC){
    char *p = strstr(line, ".data");
    int result;
    int count = 0;

    if (!p) return FALSE;
    p += 5;
    while (*p && *p != '\n') {
        skip_spaces(&p);
        if (*p == '\0' || *p == '\n')
            break;

        result = read_data_item(&p, data_image, DC);

        if (result == FALSE) 
            return FALSE;
        count++;
        if (result == DATA_DONE)
            break;
    }
    if (count == 0)
        return FALSE;

    return TRUE;
}


/*
 * This function encodes characters from a .string directive.
 */
static int encode_string_values(char *line,int data_image[],int *DC){
    char *s = strchr(line, '"');
    char *e;
    int i;

    if (!s) return FALSE;
    e = strrchr(s + 1, '"');
    if (!e) return FALSE;
   /* store every character between the quotes */
    for (i = 1; s + i < e; i++)
        data_image[(*DC)++] = (int)s[i];

    data_image[(*DC)++] = 0;
    e++;
    while (*e && isspace((unsigned char)*e))
        e++;
    if (*e != '\0' && *e != '\n')
        return FALSE;

    return TRUE;
}


/*
 * This function adds a label to the symbol table if needed.
 */
static int add_label_if_needed(Symbol **head,char *lab,int has,int val,int type,int ln){
    if (has) {
        if (!valid_label(lab, *head, ln))
            return FALSE;
        add_symbol(head, lab, val, type);
    }
    return TRUE;
}

/*
 * This function handles a .data directive line.
 */
static int data(char *line,Symbol **head,char *lab,int has,int *DC,int data_image[],int ln){
    if (!add_label_if_needed(head, lab, has, *DC, SYMBOL_DATA, ln))
        return FALSE;

    if (!encode_data_values(line , data_image, DC)) {
        printf("Error line %d: bad .data\n", ln);
        return FALSE;
    }
    return TRUE;
}

/*
 * This function handles a .string directive line.
 */
static int string(char *line,Symbol **head,char *lab,int has,int *DC,int data_image[],int ln){
    if (!add_label_if_needed(head, lab, has, *DC, SYMBOL_DATA, ln))
        return FALSE;

    if (!encode_string_values(line, data_image, DC)) {
        printf("Error line %d: bad .string\n", ln);
        return FALSE;
    }
    return TRUE;
}

/*
 * This function handles an .extern directive.
 */
static int h_extern(char **p,Symbol **head,int has,int ln){
    char name[MAX_WORD_LENGTH] = "";
    Symbol *s;
    word(p, name);

    if (has) {
        printf("Error line %d: label before .extern not allowed\n", ln);
        return FALSE;
    }
    if (!name[0] || reserved(name)) {
        printf("Error line %d: bad extern\n", ln);
        return FALSE;
    }
    s = find_symbol(*head, name);
    if (s) {
        if (s->type == SYMBOL_ENTRY) {
            printf("Error line %d: symbol %s cannot be both extern and entry\n", ln, name);
            return FALSE;
        }
        printf("Error line %d: duplicate label %s\n", ln, name);
        return FALSE;
    }
    add_symbol(head, name, 0, SYMBOL_EXTERN);
    return TRUE;
}


/*
 * This function handles instruction lines
 * and updates the instruction counter.
 */
static int instruction(char *p,char *w,char *lab,int has,Symbol **head,int *IC,int ln){
    if (!add_label_if_needed(head, lab, has, *IC, SYMBOL_CODE, ln))
        return FALSE;

    *IC += ins_words(p - strlen(w));
    return TRUE;
}

/*
 * This function handles assembler directives.
 */
static int directive(char *w,char *line,char **p,Symbol **head,char *lab,int has,int *DC,int data_image[],int ln){
    if (!strcmp(w, ".data"))
        return data(line, head, lab, has, DC, data_image, ln);

    if (!strcmp(w, ".string"))
        return string(line, head, lab, has, DC, data_image, ln);

    if (!strcmp(w, ".extern"))
        return h_extern(p, head, has, ln);

    return TRUE;
}

/*
 * This function handles one source line.
 */
static int h_line(char *line,Symbol **head,int *IC,int *DC,int data_image[],int ln){
    char *p = line;
    char w[MAX_WORD_LENGTH] = "";
    char lab[MAX_WORD_LENGTH] = "";
    char *colon;
    int has = FALSE; /* indicates if the line contains a label */
    
    if (empty(line)) return TRUE;

    skip(&p);
    colon = strchr(p,':');
    if (colon) {
        has = TRUE;
        extract_label(p, lab);
        skip_label(&p);
    }
    skip(&p);
    word(&p, w);
    if (!w[0]) return TRUE;

    if (detect_directive(w))
        return directive(w, line, &p, head, lab, has, DC, data_image, ln);
    if (detect_instruction(w))
        return instruction(p, w, lab, has, head, IC, ln);

    printf("Error line %d: invalid instruction %s\n", ln, w);
    return FALSE;
}

/*
 * This function performs the first pass on the source file.
 * It reads all lines and builds the symbol table.
 */
int first_pass(FILE *fp, Symbol **head, int *IC, int *DC, int data_image[]){
    char line[LINE_BUFFER_SIZE];
    int ln = 0;  /* current line number */
    int err = FALSE; /* indicates if errors were found */ 

    while (read_line(fp, line) != READ_LINE_EOF) {
        ln++;
        if (!h_line(line, head, IC, DC, data_image, ln))
            err = TRUE;
    }
    /* update addresses of data symbols after first pass */
    update_data_symbols(*head, *IC);
    return !err;
}
