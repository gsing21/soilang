#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stdlib.h>

#define SV_Fmt "%.*s"
#define SV_Args(s) (int) (s).len, (s).data

typedef struct {
    char* data;
    size_t len;
}String_View;

String_View sv_from_cstr(char* src, int start, int end);
bool is_whitespace(char);
bool is_alphabetical(char);
bool is_numeric(char);
bool is_newline(char);

#endif
