#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "constants.h"
#include "file_utils.h"
#include "pre_assembler.h"
#include "first_pass.h"
#include "second_pass.h"
#include "symbols.h"

/*
 * This function builds all file names
 * from the base file name.
 */
static void build_file_names(char *base,char *as,char *am,char *ob,char *ent,char *ext){
    sprintf(as,"%s.as",base);
    sprintf(am,"%s.am",base);
    sprintf(ob,"%s.ob",base);
    sprintf(ent,"%s.ent",base);
    sprintf(ext,"%s.ext",base);
}

/*
 * This function checks if a file is empty.
 */
static int file_is_empty(char *filename){
    FILE *f=fopen(filename,"r");
    int c;

    if(!f) return TRUE;

  /* read first character to check if the file has content */
    c=fgetc(f);

    fclose(f);

    return c==EOF;
}

/*
 * This function runs the pre assembler stage.
 */
static int run_pre(char *as_name,char *am_name){
    FILE *as_file,*am_output;
    as_file=open_input_file(as_name);

    if(!as_file) return FALSE;
    am_output=fopen(am_name,"w");
    if(!am_output){
        fclose(as_file);
        return FALSE;
    }
    if(!pre_assembler(as_file,am_output)){
        fclose(as_file);
        fclose(am_output);

/* remove temporary .am file if pre assembler failed */
        remove(am_name);
        return FALSE;
    }
    fclose(as_file);
    fclose(am_output);

    return TRUE;
}

/*
 * This function runs the first pass stage.
 */
static int run_first(char *am_name,FILE **am_file,Symbol **table,
                     int *IC,int *DC,int data_image[]){

    *am_file=open_input_file(am_name);
    if(!*am_file){
        remove(am_name);
        return FALSE;
    }

    if(!first_pass(*am_file,table,IC,DC,data_image)){
        fclose(*am_file);

        remove(am_name);
        return FALSE;
    }
    return TRUE;
}

/*
 * This function opens the output files.
 */
static int open_outputs(char *ob_name,char *ent_name,char *ext_name,
                        FILE **ob,FILE **ent,FILE **ext){

    *ob=fopen(ob_name,"w");
    *ent=fopen(ent_name,"w");
    *ext=fopen(ext_name,"w");

    if(!*ob || !*ent || !*ext){

/* close every file that was opened successfully */
        if(*ob) fclose(*ob);
        if(*ent) fclose(*ent);
        if(*ext) fclose(*ext);

        return FALSE;
    }

    return TRUE;
}

/*
 * This function writes the data image
 * to the object file.
 */
static void write_data(FILE *ob,int ICF,int DC,int data_image[]){
    int j;

    for(j=0;j<DC;j++)

/* data starts after the final instruction address */
        fprintf(ob,"%04d %03X A\n",ICF+j,data_image[j]&WORD_MASK);
}

/*
 * This function closes all output files.
 */
static void close_outputs(FILE *ob,FILE *ent,FILE *ext){
    fclose(ob);
    fclose(ent);
    fclose(ext);
}

/*
 * This function removes entry and extern files
 * if they are empty.
 */
static void remove_empty_files(char *ent_name,char *ext_name){
    if(file_is_empty(ent_name))
        remove(ent_name);

    if(file_is_empty(ext_name))
        remove(ext_name);
}

/*
 * This function processes one source file.
 * It runs all assembler stages.
 */
static int process_file(char *base){
    FILE *am_file = NULL, *ob_file, *ent_file, *ext_file;
    char as_name[MAX_FILE_NAME],am_name[MAX_FILE_NAME];
    char ob_name[MAX_FILE_NAME],ent_name[MAX_FILE_NAME],ext_name[MAX_FILE_NAME];
    Symbol *table = NULL;
    int IC = START_ADDRESS, DC = 0, ICF;
    int data_image[MAX_DATA_SIZE] = {0};
    int first_ok, second_ok;

    build_file_names(base,as_name,am_name,ob_name,ent_name,ext_name);
    printf("\n Processing file: %s \n",as_name);

    if(!run_pre(as_name,am_name))
        return FALSE;

    first_ok = run_first(am_name,&am_file,&table,&IC,&DC,data_image);
    ICF = IC;

    if(first_ok && am_file)
        rewind(am_file);
    else
        am_file = NULL;
    if(!open_outputs(ob_name,ent_name,ext_name,&ob_file,&ent_file,&ext_file)){
        if(am_file) fclose(am_file);
        if(table) free_symbol_table(table);
        remove(am_name);
        return FALSE;
    }

    fprintf(ob_file,"%d %d\n",ICF-START_ADDRESS,DC);
    if(first_ok)
        second_ok = second_pass(am_file,table,ob_file,ent_file,ext_file);
    else
        second_ok = FALSE;
    if(first_ok && second_ok){
        write_data(ob_file,ICF,DC,data_image);
        printf("Finished %s\n",base);
    } else {
        remove(ob_name);
        remove(ent_name);
        remove(ext_name);
    }

    close_outputs(ob_file,ent_file,ext_file);
    if(am_file) fclose(am_file);
    if(table) free_symbol_table(table);
    remove_empty_files(ent_name,ext_name);

    return first_ok && second_ok;
}

/*
 * Main function of the assembler program.
 * It gets file names from the command line
 * and processes each one.
 */
int main(int argc,char *argv[]){
    int i;
    int overall_success=TRUE; /* TRUE only if all files were processed */

    if(argc<2){
        fprintf(stderr,"Usage: %s <file1> <file2> ...\n",argv[0]);
        return ERROR_CODE;
    }
    /* process each file from the command line */
    for(i=1;i<argc;i++){
    /* if one file failed, final return value will indicate failure */
        if(!process_file(argv[i]))
            overall_success=FALSE;
    }

    return overall_success ? 0 : ERROR_CODE;
}
