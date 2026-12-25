#include "header.h"

int main(int argc, char **argv)
{
    if(argc != 2){
        printf("Invalid usage !!\n");
        printf("Usage : ./mypreprocessor filename.c\n");
        return 0;
    }

    FILE *fp = fopen(argv[1], "r");

    if(fp == NULL){
        printf("Invalid file name.....\n");
        return 0;
    }

    // STEP 1 - HEADER FILE INCLUSION
    include_header_files(fp);
    fclose(fp);

    // STEP 2 - COMMENT REMOVAL
    FILE *fp1 = fopen("inputfile.i", "r");

    if(fp1 == NULL)
        return 0;

    remove_comments(fp1);
    fclose(fp1);

    // STEP 3 - MACRO REPLACEMENT
    FILE *fp2 = fopen("comments_removed.i", "r");

    if(fp2 == NULL)
        return 0;

    replace_macro(fp2);
    fclose(fp2);

    printf("Preprocessing completed successfully!\n");

    return 0;
}
