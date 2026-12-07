#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/*
     T   O   D   O :
    ___ ___ __  ___
     |  | | | \ | |
     |  | | | | | | O
     |  |_| |_/ |_| O
     1: Finish eq boilerplate function near 105
     2: Finish all mau (especcially code do ... end that allows transpiled comments and direct C)
     3: Debug
     4: Touch grass
     */
typedef struct{
    char *data;
   size_t length;
} string;

typedef enum{
    t_nil,
    t_num,
    t_str
} type;

typedef struct {
    type vartype;
    union {
        int64_t number;
        string str;
    } as;
} var;
/*This code (^up here^) is boilerplate code used to have Variables and more*/ 

char *slice(char *source, int index, int size) {
    char *out = malloc(size + 1);
    for (int n = index; n < index + size; n++) {
        out[n - index] = source[n];
    }
    out[size] = '\0';
    return out;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: 'mau <file>', see -h for more!");
        return 1;
    } else if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        printf("Mau transpiler help;\nUsage: 'maulua <file>'\n\nFlags:\n-h --help   prints this message\n\nGood luck!");
        return 0;
    }

    FILE *src = NULL;
    FILE *out = NULL;
    
    src = fopen(argv[1],"r");

    if(!src) {
        printf("Error opening file, maybe it doesnt exist?");
        return 1;
    }

    if (argc >= 3) {
        out = fopen(argv[2], "w");
    } else {
        out = fopen("out.c", "w");
    }
    if (!out) { printf("Error creating output file!\n(I HAVE NO IDEA HOW THIS HAPPENED)"); fclose(src); return 1; }

    char line[256];
    fputs(
        "#include <stdio.h>\n"
        "#include <stdint.h>\n"
        "#include <stdlib.h>\n"
        "#include <string.h>\n\n"
        "typedef struct {\n"
        "    char *data;\n"
        "    size_t length;\n"
        "} string;\n\n"
        "typedef enum {\n"
        "    t_num,\n"
        "    t_str,\n"
        "    t_nil\n"
        "} type;\n\n"
        "typedef struct {\n"
        "    type vartype;\n"
        "    union {\n"
        "        int64_t number;\n"
        "        string str;\n"
        "    } as;\n"
        "} var;\n\n"
        "void addnull(string *s) {\n"
        "    if (s != NULL && s->data != NULL) {\n"
        "        s->data[s->length] = '\\0';\n"
        "    }\n"
        "}\n\n"
        "void printvar(var v) {\n"
        "    if (v.vartype == t_num) printf(\"%ld\", v.as.number);\n"
        "    else if (v.vartype == t_str) printf(\"%.*s\", (int)v.as.str.length, v.as.str.data);\n"
        "    else printf(\"nil value\");\n"
        "}\n\n"
        "int eq(var a, var b) {\n"
        "    if (a.vartype != b.vartype) return 0;\n"
        "    if (a.vartype == t_nil) return 1;\n"
        "    if (a.vartype == t_num) return (a.as.number == b.as.number);\n"
        "    if (a.vartype == t_str) {\n"
        "        return (a.as.str.length == b.as.str.length &&\n"
        "           memcmp(a.as.str.data, b.as.str.data, a.as.str.length) == 0);\n"
        "    }\n"
        "    return 0;\n"
        "}\n\n"

        "int main(void) {\n",
        out
    );
    int sidx; //start index
    while (fgets(line, sizeof(line), src) != NULL) {
        for(sidx = 0; sidx < (int)sizeof(line) && line[sidx] != '~';sidx++) {
            if(line[sidx] != '\t' && line[sidx] != ' ') {break;}
        }
        if(strncmp(&line[sidx], "println", 7) == 0) {
            fprintf(out,"\tprintf(\"");
            for(int i = sidx + 8;line[i] != '\0' && line[i] != '~' && line[i] != '\n';i++) {
                fputc(line[i],out);
            }
            fprintf(out,"\\n\");\n");
        } else if(strncmp(&line[sidx], "printvar", 8) == 0) {
            fprintf(out, "\tprintvar(");
            for (int i = sidx + 9; line[i] != '\0' && line[i] != '~' && line[i] != '\n'; i++) {
                fputc(line[i], out);
            }
            fprintf(out, ");\n");
        } else if(strncmp(&line[sidx], "print", 5) == 0) {
            fprintf(out, "\tprintf(\"");
            for (int i = sidx + 6; line[i] != '\0' && line[i] != '~' && line[i] != '\n'; i++) {
                fputc(line[i], out);
            }
            fprintf(out, "\");\n");
        } else if(strncmp(&line[sidx], "halt", 4) == 0) {
            fprintf(out,"\treturn 0;\n}");
            fclose(src); fclose(out);
            return 0;
        } else if(strncmp(&line[sidx], "code~", 5) == 0) {
            while(fgets(line,sizeof(line),src) != NULL) {
                if (line[sidx] == '~') break;
                fputs(line,out);
            }
        } else if(strncmp(&line[sidx], "var", 3) == 0) {
            fputs("\tvar ", out);
            for(int i = sidx + 4;line[i] != '\0' && line[i] != '~' && line[i] != '\n';i++) {
                fputc(line[i],out);
            }
            fputs(";\n", out);
        } else if(strncmp(&line[sidx], "type", 4) == 0) {
            int i;
            fputc('\t', out);
            for(i = sidx + 5;line[i] != '\0' && line[i] != '~' && line[i] != ' ' && line[i] != '\n';i++) {
                fputc(line[i],out);
            }
            fputs(".vartype = ", out);
            if (line[i] == ' ') i++;
            for(;line[i] != '\0' && line[i] != '~' && line[i] != ' ' && line[i] != '\n';i++) {
                fputc(line[i],out);
            }
            fputs(";\n",out);
        } else if(strncmp(&line[sidx], "set", 3) == 0) {
            int i;
            fputc('\t', out);
            for(i = sidx + 4;line[i] != '\0' && line[i] != '~' && line[i] != ' ' && line[i] != '\n';i++) {
                fputc(line[i],out);
            }
            fputs(" = ", out);
            if (line[i] == ' ') i++;
            for(;line[i] != '\0' && line[i] != '~' && line[i] != '\n';i++) {
                fputc(line[i],out);
            }
            fputs(";\n", out);
        } else if(strncmp(&line[sidx], "if", 2) == 0) {
            fputs("\tif (", out);
            for(int i = sidx + 3;line[i] != '\0' && line[i] != '~' && line[i] != ')' && line[i] != '\n';i++) {
                fputc(line[i],out);
            }
            fputs(") {\n", out);
        } else if(strncmp(&line[sidx], "loop", 4) == 0) {
            fputs("\twhile (1) {\n", out);
        } else if(strncmp(&line[sidx], "end", 3) == 0) {
            fputs("\t}\n", out);
        }
    }
    fprintf(out,"\treturn 0;\n}");
    fclose(src); fclose(out);
    return 0;
}
