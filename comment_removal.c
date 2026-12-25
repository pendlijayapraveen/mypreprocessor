#include "header.h"

void remove_comments(FILE *fp)
{
    FILE *fd = fopen("comments_removed.i", "w");
    if(fd == NULL){
        printf("Destination File opening failed\n");
        return;
    }

    char str[300];
    int flag = 0;
    while(fgets(str, sizeof(str), fp) != NULL){

        // FOR MULTI LINE COMMENTS .....
        if(flag){
            char *ptr = strstr(str, "*/");
            if(ptr != NULL) flag = 0;
            continue;
        }

        char *sptr = strstr(str, "/*");
        if(sptr != NULL) {
            flag = 1;
            continue;
        }

        // FOR SINGLE LINE COMMENTS .....
        char *ptr = strstr(str, "//");
        if(ptr != NULL) *ptr = '\0';
        fprintf(fd, "%s", str);
        if(ptr != NULL) fprintf(fd, "\n");
    }

    fclose(fd);
}
