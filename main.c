#include <stdio.h>
#include "lexer.h"

int main(int argc, char* argv[]){
    if (argc != 2){
        printf("Usage: soi <file>");
        return -1;
    }

    FILE* f = fopen(argv[1], "r");
    if (f == NULL){
        printf("File Not found: %s", argv[1]);
        return 1;
    }

    fseek(f, 0, SEEK_END);
    int file_length = ftell(f);
    fseek(f, 0, SEEK_SET);

    char new_src[file_length + 1];
    int c;
    int i = 0;

    while((c = fgetc(f)) != EOF){
        new_src[i++] = (char)c;
    }

    new_src[file_length] = '\0';

    printf("%s\n\n", new_src);

    fclose(f);

    Vec vec = new_vec(20);

    tokenize(new_src, &vec);

    for (size_t i = 0; i < vec.size; i++){
        printf("------------------------\n");
        printf("Token #%zu:\n", i+1);
        printf("Type: %s\n", cstr_from_token_type(get(vec, i).type));
        printf("lexeme: "SV_Fmt"\n", SV_Args(get(vec,i).lexeme));
        printf("col: %d\n", get(vec,i).col);
        printf("line: %d\n", get(vec,i).line);
    }


    return 0;
}

