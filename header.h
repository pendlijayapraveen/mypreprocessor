#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 1000

struct macro
{
    char name[50];
    char arg[50];
    char value[1000];
    int type;
};

extern struct macro macros[MAX];
extern int count;

void include_header_files(FILE *fp);
void copy_header_file(char *str);
void remove_comments(FILE *fp);
void replace_macro(FILE *fp);

#endif
