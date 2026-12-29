#ifndef _VECTOR_H
#define _VECTOR_H

#include <stdlib.h>
#include "token.h"

typedef struct {
    Token* tokens;
    size_t size;
    size_t capacity;
}Vec;

Vec new_vec(size_t);
int resize_vec(Vec*);
void push_back(Vec*, Token);
Token get(Vec, size_t);
#endif
