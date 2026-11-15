assembler: main.o file_utils.o directives.o first_pass.o second_pass.o symbols.o pre_assembler.o instruction_utils.o
	gcc -g -Wall -ansi -pedantic main.o file_utils.o directives.o first_pass.o second_pass.o symbols.o pre_assembler.o instruction_utils.o -o assembler

main.o: main.c file_utils.h directives.h first_pass.h second_pass.h symbols.h pre_assembler.h instruction_utils.h constants.h
	gcc -c -g -Wall -ansi -pedantic main.c -o main.o

file_utils.o: file_utils.c file_utils.h constants.h
	gcc -c -g -Wall -ansi -pedantic file_utils.c -o file_utils.o

directives.o: directives.c directives.h constants.h
	gcc -c -g -Wall -ansi -pedantic directives.c -o directives.o

first_pass.o: first_pass.c first_pass.h symbols.h directives.h file_utils.h constants.h
	gcc -c -g -Wall -ansi -pedantic first_pass.c -o first_pass.o

second_pass.o: second_pass.c second_pass.h symbols.h directives.h file_utils.h instruction_utils.h constants.h
	gcc -c -g -Wall -ansi -pedantic second_pass.c -o second_pass.o

symbols.o: symbols.c symbols.h constants.h
	gcc -c -g -Wall -ansi -pedantic symbols.c -o symbols.o

pre_assembler.o: pre_assembler.c pre_assembler.h directives.h file_utils.h instruction_utils.h constants.h
	gcc -c -g -Wall -ansi -pedantic pre_assembler.c -o pre_assembler.o

instruction_utils.o: instruction_utils.c instruction_utils.h constants.h
	gcc -c -g -Wall -ansi -pedantic instruction_utils.c -o instruction_utils.o
