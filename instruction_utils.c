#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "instruction_utils.h"
#include "constants.h"

/*
 * This function checks if a word
 * is a valid instruction.
 */
int detect_instruction(char *word)
{
    if(strcmp(word,"mov")==0) return TRUE;
    if(strcmp(word,"cmp")==0) return TRUE;
    if(strcmp(word,"add")==0) return TRUE;
    if(strcmp(word,"sub")==0) return TRUE;
    if(strcmp(word,"lea")==0) return TRUE;
    if(strcmp(word,"clr")==0) return TRUE;
    if(strcmp(word,"not")==0) return TRUE;
    if(strcmp(word,"inc")==0) return TRUE;
    if(strcmp(word,"dec")==0) return TRUE;
    if(strcmp(word,"jmp")==0) return TRUE;
    if(strcmp(word,"bne")==0) return TRUE;
    if(strcmp(word,"red")==0) return TRUE;
    if(strcmp(word,"prn")==0) return TRUE;
    if(strcmp(word,"jsr")==0) return TRUE;
    if(strcmp(word,"rts")==0) return TRUE;
    if(strcmp(word,"stop")==0) return TRUE;
    return FALSE;
}

/*
 * This function skips white spaces in the line.
 */
static void skip_spaces(char **p){
    while(**p && isspace((unsigned char)**p))
        (*p)++;
}

/*
 * This function reads one word from the line.
 */
static void get_word_l(char **p,char *word){
    int i=0;
    skip_spaces(p);
    while(**p && !isspace((unsigned char)**p) && **p!=',' && i<MAX_WORD_LENGTH-LAST_CHARACTER){
        word[i++]=**p;
        (*p)++;
    }
    word[i]='\0';
}

/*
 * This function reads up to two operands
 * from an instruction line.
 */
static void parse_operands(char *p,char *op1,char *op2){
    op1[0]=op2[0]='\0';
    skip_spaces(&p);
    if(!*p) return;
    get_word_l(&p,op1);
    skip_spaces(&p);
    if(*p==','){
        p++;
        get_word_l(&p,op2);
    }
}

/*
 * This function returns the opcode
 * of an instruction.
 */
int get_opcode(const char *instruction){
    if(!strcmp(instruction,"mov")) return MOV;
    if(!strcmp(instruction,"cmp")) return CMP;
    if(!strcmp(instruction,"add")) return ADD;
    if(!strcmp(instruction,"sub")) return ADD;
    if(!strcmp(instruction,"lea")) return LEA;
    if(!strcmp(instruction,"clr")) return CLR;
    if(!strcmp(instruction,"not")) return CLR;
    if(!strcmp(instruction,"inc")) return CLR;
    if(!strcmp(instruction,"dec")) return CLR;
    if(!strcmp(instruction,"jmp")) return JMP;
    if(!strcmp(instruction,"bne")) return JMP;
    if(!strcmp(instruction,"jsr")) return JMP;
    if(!strcmp(instruction,"red")) return RED;
    if(!strcmp(instruction,"prn")) return PRN;
    if(!strcmp(instruction,"rts")) return RTS;
    if(!strcmp(instruction,"stop")) return STOP;
    return INVALID_VALUE;
}

/*
 * This function returns the funct value
 * of an instruction.
 */
int get_funct(const char *instruction){
    if(!strcmp(instruction,"mov")) return NO_FUNCT;
    if(!strcmp(instruction,"cmp")) return NO_FUNCT;
    if(!strcmp(instruction,"add")) return FUNCT_ADD;
    if(!strcmp(instruction,"sub")) return FUNCT_SUB;
    if(!strcmp(instruction,"lea")) return NO_FUNCT;
    if(!strcmp(instruction,"clr")) return FUNCT_CLR;
    if(!strcmp(instruction,"not")) return FUNCT_NOT;
    if(!strcmp(instruction,"inc")) return FUNCT_INC;
    if(!strcmp(instruction,"dec")) return FUNCT_DEC;
    if(!strcmp(instruction,"jmp")) return FUNCT_JMP;
    if(!strcmp(instruction,"bne")) return FUNCT_BNE;
    if(!strcmp(instruction,"jsr")) return FUNCT_JSR;
    if(!strcmp(instruction,"red")) return NO_FUNCT;
    if(!strcmp(instruction,"prn")) return NO_FUNCT;
    if(!strcmp(instruction,"rts")) return NO_FUNCT;
    if(!strcmp(instruction,"stop")) return NO_FUNCT;
    return NO_FUNCT;
}

/*
 * This function returns the addressing type
 * of an operand.
 */
static int get_addressing_type(const char *op){
    if(!op || !op[0]) return ADDRESS_IMMEDIATE;
    if(op[0]=='#') return ADDRESS_IMMEDIATE;  /* immediate addressing starts with # */
    if(op[0]=='%') return ADDRESS_RELATIVE;  /* relative addressing starts with % */
    /* register addressing uses r0-r7 */
    if(strlen(op)==2 && op[0]=='r' && op[1]>='0' && op[1] <= '0'+ LAST_REGISTER)
        return ADDRESS_REGISTER;
    /* otherwise it is direct addressing */
    return ADDRESS_DIRECT;
}

/*
 * This function checks if an operand
 * is a register.
 */
static int is_register_operand(const char *op){
    return strlen(op)==2 && op[0]=='r' && op[1]>='0' && op[1] <='0'+ LAST_REGISTER;
}


/*
 * This function prints one machine word
 * to the output file.
 */
static void print_word(FILE *output,int address,int value,char are){
    /* WORD_MASK keeps only the needed bits of the word */
    fprintf(output,"%04d %03X %c\n",address,value & WORD_MASK,are);
}

/*
 * This function builds the first machine word
 * of an instruction.
 */
static int build_first_word(int opcode,int funct,int src_addr,int dst_addr){
    int word=0;
    word |= (opcode & FOUR_BIT_MASK) << OPCODE_SHIFT;  /* put opcode bits in their place */
    word |= (funct & FOUR_BIT_MASK) << FUNCT_SHIFT;/* put funct bits in their place */
    word |= (src_addr & TWO_BIT_MASK) << SRC_ADDR_SHIFT;/* put source addressing bits in their place */
    word |= (dst_addr & TWO_BIT_MASK);  /* put destination addressing bits in their place */
    return word;
}


/*
 * This function sets the source and destination
 * addressing types.
 */
static void set_addressing(char *op1,char *op2,int *src_addr,int *dst_addr){
    if(op1[0] && op2[0]){
        *src_addr=get_addressing_type(op1);
        *dst_addr=get_addressing_type(op2);
    }else if(op1[0]){
        *dst_addr=get_addressing_type(op1);
    }
}

/*
 * This function encodes one operand.
 */
static int encode_operand(char *op, int *address, FILE *output, Symbol *t, int ln){
    Symbol *s;
    int curr;

    if(op[0]=='#'){
        print_word(output,(*address)++,atoi(op+1)&WORD_MASK,ABSOLUTE);
        return TRUE;
    }
    /* register */
    if(is_register_operand(op)){
        print_word(output,(*address)++,1<<(op[1]-'0'),ABSOLUTE);
        return TRUE;
    }
    /* relative (%LABEL) */
    if(op[0]=='%'){
        s = find_symbol(t, op+1);
        if(!s){
            printf("Error line %d: undefined label %s\n", ln, op+1);
            return FALSE;
        }
        if(s->type == SYMBOL_EXTERN){
            printf("Error line %d: relative addressing to extern label %s is not allowed\n", ln, op+1);
            return FALSE;
        }
        curr = *address;
        (*address)++;
        print_word(output, curr, (s->address - curr) & WORD_MASK, ABSOLUTE);
        return TRUE;
    }

    /* direct label */
    s = find_symbol(t, op);
    if(!s){
        printf("Error line %d: undefined label %s\n", ln, op);
        return FALSE;
    }

    if(s->type == SYMBOL_EXTERN)
        print_word(output,(*address)++,0,'E');
    else
        print_word(output,(*address)++,s->address,'R');

    return TRUE;
}

/*
 * This function encodes all operands
 * of an instruction.
 */
static int encode_all_operands(char *op1,char *op2,int *address,FILE *output, Symbol *t, int ln){
    if(op1[0] && op2[0]){
        if(!encode_operand(op1,address,output,t,ln)) return FALSE;
        if(!encode_operand(op2,address,output,t,ln)) return FALSE;
    }else if(op1[0]){
        if(!encode_operand(op1,address,output,t,ln)) return FALSE;
    }
    return TRUE;
}
/*
 * Checks if the addressing modes used in an instruction are valid.
 */
static int valid_addressing(const char *inst, int src, int dst){
    if (!strcmp(inst, "mov"))
        return src != ADDRESS_RELATIVE && dst != ADDRESS_IMMEDIATE && dst != ADDRESS_RELATIVE;
    if (!strcmp(inst, "cmp"))
        return src != ADDRESS_RELATIVE && dst != ADDRESS_RELATIVE;
    if (!strcmp(inst, "add") || !strcmp(inst, "sub"))
        return src != ADDRESS_RELATIVE && dst != ADDRESS_IMMEDIATE && dst != ADDRESS_RELATIVE;
    if (!strcmp(inst, "lea"))
        return src == ADDRESS_DIRECT && dst != ADDRESS_IMMEDIATE && dst != ADDRESS_RELATIVE;
    if (!strcmp(inst, "clr") || !strcmp(inst, "not") || !strcmp(inst, "inc") ||
        !strcmp(inst, "dec") || !strcmp(inst, "red"))
        return dst != ADDRESS_IMMEDIATE && dst != ADDRESS_RELATIVE;
    if (!strcmp(inst, "jmp") || !strcmp(inst, "bne") || !strcmp(inst, "jsr"))
        return dst == ADDRESS_DIRECT || dst == ADDRESS_RELATIVE;
    if (!strcmp(inst, "prn"))
        return dst != ADDRESS_RELATIVE;
    if (!strcmp(inst, "rts") || !strcmp(inst, "stop"))
        return TRUE;

    return FALSE;
}


/*
 * This function encodes one instruction line
 * into machine words.
 */
int encode_instruction(const char *inst, const char *line, int *address, FILE *output, Symbol *t, int ln){
    char op1[MAX_WORD_LENGTH]="",op2[MAX_WORD_LENGTH]="";
    char *p=(char *)line;
    int opcode,funct,src_addr=0,dst_addr=0,word;

    parse_operands(p,op1,op2);
    opcode=get_opcode(inst);
    funct=get_funct(inst);
    set_addressing(op1,op2,&src_addr,&dst_addr);
    
    if (!valid_addressing(inst, src_addr, dst_addr)){
    printf("Error line %d: invalid addressing mode for %s\n", ln, inst);
        return FALSE;
    }
    word=build_first_word(opcode,funct,src_addr,dst_addr);
    print_word(output,(*address)++,word,ABSOLUTE);
    
    if(!encode_all_operands(op1,op2,address,output,t,ln))
        return FALSE;
    return TRUE;
}



