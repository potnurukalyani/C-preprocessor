#include"header.h"

char macro_name[100][50];
char macro_value[100][100];
char macro_param[100][50];
int macro_is_func[100] = {0};
int count = 0;

void macro(char *p, FILE *fd)
{
    char *q = p, *start, *temp;
    char key[20];
    char name[50];
    char value[100];
    char line[256];
    int i = 0, n, v;

    while(*q)
    {
        start = q;
        i = 0;
        while(*q && *q != '\n')
        {
            line[i++] = *q;
            q++;
        }
        line[i] = '\0';
        if(*q == '\n') q++;

        if(sscanf(line, " %s", key))
        {
            if(strncmp(key, "#include",8) == 0)
            {
                temp = start;
                while(temp < q)
                {
                    if(*temp != '\n') *temp = ' ';
                    temp++;
                }
            }
            else if(strcmp(key, "#define") == 0)
            {
                temp = start + 7;
                n = 0;
                v = 0;
                while(*temp == ' ') temp++;
                while(*temp != ' ' && *temp != '\t' && *temp != '\n' && *temp != '\0' && *temp != '(')
                {
                    name[n++] = *temp;
                    temp++;
                }
                name[n] = '\0';

                macro_is_func[count] = 0;
                macro_param[count][0] = '\0';
                if(*temp == '(')
                {
                    temp++;
                    int pi = 0;
                    while(*temp && *temp != ')')
                    {
                        macro_param[count][pi++] = *temp;
                        temp++;
                    }
                    macro_param[count][pi] = '\0';
                    if(*temp == ')') temp++;
                    macro_is_func[count] = 1;
                }
                while(*temp == ' ' || *temp == '\t') temp++;
                while(*temp && *temp != '\n')
                {
                    value[v++] = *temp;
                    temp++;
                }
                value[v] = '\0';
                strcpy(macro_name[count], name);
                strcpy(macro_value[count], value);
                count++;
                temp = start;
                while(temp < q)
                {
                    if(*temp != '\n') *temp = ' ';
                    temp++;
                }
            }
        }
    }
    replace(p, fd);
}

void replace(char *p, FILE *fd)
{
    char word[50];
    char q;
    int i, j, found;
    while(*p)
    {
        if(*p == '"')
        {
            q = *p;
            fputc(*p++, fd);
            while(*p && *p != q) fputc(*p++, fd);
            if(*p == q) fputc(*p++, fd);
        }
        else if((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || *p == '_')
        {
            i = 0;
            while((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9') || *p == '_')
            {
                word[i++] = *p;
                p++;
            }
            word[i] = '\0';
            found = 0;
            for(j = 0; j < count; j++)
            {
                if(strcmp(word, macro_name[j]) == 0)
                {
                    found = 1;
                    if(macro_is_func[j] == 1 && *p == '(')
                    {
                        p++;
                        char arg[50];
                        int k = 0;
                        int depth = 1;
                        while(*p && depth > 0)
                        {
                            if(*p == '(') depth++;
                            else if(*p == ')')
                            {
                                depth--;
                                if(depth == 0) break;
                            }
                            arg[k++] = *p;
                            p++;
                        }
                        arg[k] = '\0';
                        if(*p == ')') p++;
                        int m = 0;
                        int plen = strlen(macro_param[j]);
                        while(macro_value[j][m] != '\0')
                        {
                            if(strncmp(&macro_value[j][m], macro_param[j], plen) == 0)
                            {
                                fputs(arg, fd);
                                m += plen;
                            }
                            else
                            {
                                fputc(macro_value[j][m], fd);
                                m++;
                            }
                        }
                    }
                    else
                    {
                        fputs(macro_value[j], fd);
                    }
                    break;
                }
            }
            if(found == 0) fputs(word, fd);
        }
        else
        {
            fputc(*p, fd);
            p++;
        }
    }
}
