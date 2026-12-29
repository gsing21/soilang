#include "vector.h"

Vec new_vec(size_t capacity){
    if (capacity == 0) return (Vec){0};

    Token* list = malloc(sizeof(Token) * capacity);

    return (Vec) {
        .tokens = list,
        .size = 0,
        .capacity = capacity
    };
}

void push_back(Vec* vec, Token new_token){
    if(!vec || !vec->tokens){
        return;
    }

    if (vec->size == vec->capacity){
        if (resize_vec(vec)) {
            return;
        }
    }

    vec->tokens[vec->size] = new_token;
    vec->size++;
}

int resize_vec(Vec* vec){
    size_t new_capacity = vec->capacity * 2;

    Token* temp_list = realloc(vec->tokens, sizeof(Token) * new_capacity);
    if (!temp_list){
        return -1;
    }

    vec->tokens = temp_list;
    vec->capacity = new_capacity;
    return 0;
}

Token get(Vec vec, size_t index){
    return vec.tokens[index];
}
