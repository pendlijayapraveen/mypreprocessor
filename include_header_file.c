#include "header.h"

void copy_header_file(char *str) {

    FILE *fd = fopen("inputfile.i", "a");
    if (fd == NULL) {
        printf("Destination File opening failed\n");
        return;
    }

    char path[200];
    snprintf(path, sizeof(path), "/usr/include/%s", str);
    FILE *fh = fopen(path, "r");
    if (fh == NULL) {
        printf("Header File opening failed\n");
        fclose(fd);
        return;
    }

    int ch = fgetc(fh);
    while(ch != EOF){
        fputc(ch, fd);
        ch = fgetc(fh);
    }

    for(int i=0; i<3; i++) fputc('\n', fd);

    fclose(fd);
    fclose(fh);
}

void include_header_files(FILE *fp) {

    FILE *clear = fopen("inputfile.i", "w");

    if(clear == NULL){
        printf("Error while opening the file\n");
        return;
    }

    fclose(clear);

    FILE *fd = fopen("inputfile.i", "a");

    if (fd == NULL) {
        printf("Error while opening the file\n");
        return;
    }

    char str[300];
    while(fgets(str, sizeof(str), fp) != NULL){
        char *ptr = strstr(str, "#include");
        char *cptr = strstr(str, "//");

        if((ptr != NULL) && (cptr == NULL || ptr < cptr)){

            char headerName[20];
            int flag = 0, idx = 0;

            for(int i=0; str[i]; i++){
                if(str[i] == '<'){
                    flag = 1;
                    continue;
                }
                else if(str[i] == '>') break;

                if(flag && idx < 19) {
                    headerName[idx++] = str[i];
                }
            }

            headerName[idx] = '\0';

            if(idx > 0){
                fflush(fd);
                copy_header_file(headerName);
            }
            else{
                fprintf(fd, "%s", str);
            }
        }
        else{
            fprintf(fd, "%s", str);
        }
    }

    fclose(fd);
}
