#include "utils.h"

String_View sv_from_cstr(char* src, int start, int end){
    return (String_View) {
        .data = src + start,
        .len = end - start
    };
}

bool is_whitespace(char c){
    return is_newline(c) || c == ' ' || c == '\t';
}

bool is_newline(char c){
    return c == '\n' || c == '\r';
}

bool is_alphabetical(char c){
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool is_numeric(char c){
    return c >= '0' && c <= '9';
}


