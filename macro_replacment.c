#include "header.h"

struct macro macros[MAX];
int count = 0;

void replace_macro(FILE *fp)
{
    FILE *fd = fopen("inputfile.i", "w");

    if(fd == NULL)
        return;

    char line[1000];
    char name[50], arg[50], value[1000];
    char word[1000], actual[500];

    count = 0;

    while(fgets(line, sizeof(line), fp))
    {
        char *ptr = line;

        while(isspace((unsigned char)*ptr))
            ptr++;

        if(strncmp(ptr, "#define", 7) == 0 && isspace((unsigned char)ptr[7]))
        {
            ptr += 7;

            while(isspace((unsigned char)*ptr))
                ptr++;

            int i = 0;

            name[0] = '\0';

            while((isalnum((unsigned char)*ptr) || *ptr == '_') && i < 49)
                name[i++] = *ptr++;

            name[i] = '\0';
            arg[0] = '\0';

            int type = 0;

            if(*ptr == '(')
            {
                type = 1;
                ptr++;

                i = 0;

                while(*ptr != ')' && *ptr != '\0' && i < 49)
                    arg[i++] = *ptr++;

                arg[i] = '\0';

                if(*ptr == ')')
                    ptr++;
            }

            while(isspace((unsigned char)*ptr))
                ptr++;

            strncpy(value, ptr, sizeof(value) - 1);
            value[sizeof(value) - 1] = '\0';

            value[strcspn(value, "\r\n")] = '\0';

            if(count < MAX && name[0] != '\0')
            {
                strcpy(macros[count].name, name);
                strcpy(macros[count].arg, arg);
                strcpy(macros[count].value, value);

                macros[count].type = type;

                count++;
            }

            continue;
        }

        ptr = line;

        while(*ptr)
        {
            if(isalpha((unsigned char)*ptr) || *ptr == '_')
            {
                int i = 0;

                while((isalnum((unsigned char)*ptr) || *ptr == '_') && i < 999)
                    word[i++] = *ptr++;

                word[i] = '\0';

                int found = 0;

                for(int j = 0; j < count; j++)
                {
                    if(strcmp(word, macros[j].name) == 0)
                    {
                        if(macros[j].type == 0)
                        {
                            fprintf(fd, "%s", macros[j].value);
                            found = 1;
                            break;
                        }

                        if(macros[j].type == 1 && *ptr == '(')
                        {
                            ptr++;

                            while(isspace((unsigned char)*ptr))
                                ptr++;

                            i = 0;

                            while(*ptr != ')' && *ptr != '\0' && i < 499)
                                actual[i++] = *ptr++;

                            actual[i] = '\0';

                            if(*ptr == ')')
                                ptr++;

                            char *p = macros[j].value;

                            while(*p)
                            {
                                if(isalpha((unsigned char)*p) || *p == '_')
                                {
                                    char temp[50];
                                    int k = 0;

                                    while((isalnum((unsigned char)*p) || *p == '_') && k < 49)
                                        temp[k++] = *p++;

                                    temp[k] = '\0';

                                    if(strcmp(temp, macros[j].arg) == 0)
                                        fprintf(fd, "%s", actual);
                                    else
                                        fprintf(fd, "%s", temp);
                                }
                                else
                                {
                                    fputc(*p, fd);
                                    p++;
                                }
                            }

                            found = 1;
                            break;
                        }
                    }
                }

                if(found == 0)
                    fprintf(fd, "%s", word);
            }
            else
            {
                fputc(*ptr, fd);
                ptr++;
            }
        }
    }

    fclose(fd);
}
