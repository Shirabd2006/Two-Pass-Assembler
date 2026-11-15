#ifndef CONSTANTS_H
#define CONSTANTS_H

/*
 * constants.h
 *
 * Contains all constant definitions used in the assembler project.
 * Includes limits for sizes, status codes, symbol types, addressing methods,
 * instruction opcodes, and utility values.
 *
 * This file helps keep the code clean and avoids numbers into the files.
 */

/* Size limits */
#define MAX_NAME_LENGTH 32    /* Max length for general names */
#define MAX_SYMBOL_NAME_LENGTH 31  /* Max length for symbol/label name */
#define MAX_WORD_LENGTH 31    /* Max length for a single word */
#define MAX_FILE_NAME 100     /* Max file name length */
#define MAX_LINE_LENGTH 80    /* Max length of a source line */
#define LINE_BUFFER_SIZE (MAX_LINE_LENGTH + 1)    /* Buffer including '\0' */

#define WORD_SCAN_FORMAT "%31s"      /* scanf format for word */
#define LABEL_SCAN_FORMAT "%30[^:]"  /* scanf format for word */
#define MAX_DATA_SIZE 1000           /* Max data image size */

/* Symbol types */
#define SYMBOL_CODE 0      
#define SYMBOL_DATA 1      
#define SYMBOL_EXTERN 2    
#define SYMBOL_ENTRY 3      

/* Addressing methods */
#define ADDRESS_IMMEDIATE 0
#define ADDRESS_DIRECT 1
#define ADDRESS_RELATIVE 2
#define ADDRESS_REGISTER 3

#define READ_LINE_OK 1
#define READ_LINE_EOF 0      /* End of file */
#define READ_LINE_TOO_LONG -1

#define LABEL_FOUND 1
#define LABEL_NOT_FOUND 0
#define DIRECTIVE_FOUND 1
#define NOT_A_DIRECTIVE 0

#define TRUE 1
#define FALSE 0

#define MIN_12_BIT -2048     /* Min 12-bit signed value */
#define MAX_12_BIT 2047      /* Max 12-bit signed value */


#define LAST_CHARACTER 1   /* Used for indexing last char */

#define ERROR_CODE 1
#define SUCCESS_CODE 0
#define MEMORY_ERROR 1

#define MACRO_ERROR   -1
#define MACRO_START    1

#define INVALID_VALUE -1

#define START_ADDRESS 100
#define WORD_MASK 0xFFF
#define FOUR_BIT_MASK 0xF
#define TWO_BIT_MASK 3
#define LAST_REGISTER '7'
#define ABSOLUTE 'A'
#define RELOCATABLE 'R'
#define EXTERNAL 'E'

#define OPCODE_SHIFT 8
#define FUNCT_SHIFT 4
#define SRC_ADDR_SHIFT 2

#define LINE_SKIP 2
#define DATA_DONE 2

#define NO_OPERANDS 1
#define ONE_OPERAND 2
#define TWO_OPERANDS 3

/* Instruction opcodes */
#define MOV 0
#define CMP 1
#define ADD 2
#define LEA 4
#define CLR 5
#define JMP 9
#define RED 12
#define PRN 13
#define RTS 14
#define STOP 15

/* Funct values */
#define NO_FUNCT 0
#define FUNCT_ADD 10
#define FUNCT_SUB 11
#define FUNCT_CLR 10
#define FUNCT_NOT 11
#define FUNCT_INC 12
#define FUNCT_DEC 13
#define FUNCT_JMP 10
#define FUNCT_BNE 11
#define FUNCT_JSR 12

#define ADDRESS_IMMEDIATE 0
#define ADDRESS_DIRECT 1
#define ADDRESS_RELATIVE 2
#define ADDRESS_REGISTER 3

#define MAX_MACRO_CONTENT_LENGTH 1000    /* Max macro content size */

#endif
