#include <stdbool.h>
#include <string.h>

#include "lexer.h"
#include "token.h"
#include "utils.h"
#include "vector.h"


String_View empty = (String_View){0};

int lex_index = -1;

int col = 0;
int line = 1;

int ccol = 0;
int cline = 0;

bool next(char* src, int length, int* index, char* c);
void prev(char* src, int* index, char* c);
Token make_token(TokenType type, String_View lexeme);
bool is_valid_start_char(char c);
bool is_valid_char(char c);
TokenType get_directive_from_str(String_View sv_dir);
TokenType get_token_type(String_View sv_kw);

void tokenize(char* src, Vec* vec){
    int token_start;
    char c;

    int length = strlen(src);

    while(next(src, length, &lex_index, &c)){
        token_start = lex_index;
        ccol = col;
        cline = line;
        if(is_whitespace(c)){
            while(next(src, length, &lex_index, &c) && is_whitespace(c));
            prev(src, &lex_index, &c);
		} else if(c == ':') {
			next(src, length, &lex_index, &c);
			if (c == '='){
				push_back(vec, make_token(OP_INFERENCE, empty));
			} else if (c == ':'){
				push_back(vec, make_token(DOUBLE_COLON, empty));
			} else {
				push_back(vec, make_token(COLON, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '+'){
			next(src, length, &lex_index, &c);
			if (c == '=') {
				push_back(vec, make_token(OP_ADD_ASSIGN, empty));
			} else {
				push_back(vec, make_token(OP_ADD, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '-') {
			next(src, length, &lex_index, &c);
			if (c == '>'){
				push_back(vec, make_token(OP_FUNC_RET, empty));
			} else if (c == '='){
				push_back(vec, make_token(OP_SUB_ASSIGN, empty));
			} else {
				push_back(vec, make_token(OP_SUB, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '*') {
			next(src, length, &lex_index, &c);
			if (c == '=') {
				push_back(vec, make_token(OP_MUL_ASSIGN, empty));
			} else {
				push_back(vec, make_token(OP_MUL, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '/') {
			next(src, length, &lex_index, &c);
			if (c == '/'){
				while(next(src, length, &lex_index, &c) && c != '\n');
			} else if (c == '='){
				push_back(vec, make_token(OP_DIV_ASSIGN, empty));
			} else {
				push_back(vec, make_token(OP_DIV, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '<') {
			next(src, length, &lex_index, &c);
			if (c == '=') {
				push_back(vec, make_token(OP_BIN_LESS_EQUALS, empty));
			} else if (c == '<'){	
				next(src, length, &lex_index, &c);
				if (c == '='){
					push_back(vec, make_token(OP_BIT_SHIFT_LEFT_ASSIGN, empty));
				} else {
					push_back(vec, make_token(OP_BIT_SHIFT_LEFT, empty));
					prev(src, &lex_index, &c);
				}
			} else {
				push_back(vec, make_token(OP_BIN_LESS, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '>') {
			next(src, length, &lex_index, &c);
			if (c == '=') {
				push_back(vec, make_token(OP_BIN_GREATER_EQUALS, empty));
			} else if (c == '>'){
				next(src, length, &lex_index, &c);
				if (c == '='){
					push_back(vec, make_token(OP_BIT_SHIFT_RIGHT_ASSIGN, empty));
				} else {
					push_back(vec, make_token(OP_BIT_SHIFT_RIGHT, empty));
					prev(src, &lex_index, &c);
				}
			} else {
				push_back(vec, make_token(OP_BIN_GREATER, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '%') {
			next(src, length, &lex_index, &c);
			if (c == '=') {
				push_back(vec, make_token(OP_MOD_ASSIGN, empty));
			} else {
				push_back(vec, make_token(OP_MOD, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '=') {
			next(src, length, &lex_index, &c);
			if (c == '='){
				push_back(vec, make_token(OP_BIN_EQUALS, empty));
			} else {
				push_back(vec, make_token(OP_ASSIGN, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '!') {
			next(src, length, &lex_index, &c);
			if (c == '='){
				push_back(vec, make_token(OP_BIN_NOT_EQUALS, empty));
			} else {
				push_back(vec, make_token(OP_LOGICAL_NOT, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '&') {
			next(src, length, &lex_index, &c);
			if (c == '&'){
				push_back(vec, make_token(OP_BIN_LOGICAL_AND, empty));
			} else if (c == '=') {
				push_back(vec, make_token(OP_BIT_AND_ASSIGN, empty));
			} else {
				push_back(vec, make_token(OP_BIT_AND_ADDRESS, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '|'){
			next(src, length, &lex_index, &c);
			if (c == '|') {
				push_back(vec, make_token(OP_BIN_LOGICAL_OR, empty));
			} else if (c == '=') {
				push_back(vec, make_token(OP_BIT_OR_ASSIGN, empty));
			} else {
				push_back(vec, make_token(OP_BIT_OR, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == '~'){	
			next(src, length, &lex_index, &c);
			if (c == '=') {
				push_back(vec, make_token(OP_BIT_XOR_ASSIGN, empty));
			} else {
				push_back(vec, make_token(OP_BIT_XOR_NOT, empty));
				prev(src, &lex_index, &c);
			}
		} else if (c == ','){
			push_back(vec, make_token(COMMA, empty));
		} else if (c == ';'){
			push_back(vec, make_token(SEMI_COLON, empty));
		} else if (c == '('){
			push_back(vec, make_token(LEFT_PAREN, empty));
		} else if (c == ')'){
			push_back(vec, make_token(RIGHT_PAREN, empty));
		} else if (c == '{'){
			push_back(vec, make_token(LEFT_BRACKET, empty));
		} else if (c == '}'){
			push_back(vec, make_token(RIGHT_BRACKET, empty));
		} else if (c == '['){
			push_back(vec, make_token(LEFT_SQUARE_BRACKET, empty));
		} else if (c == ']'){
			push_back(vec, make_token(RIGHT_SQUARE_BRACKET, empty));
		} else if (c == '^'){
			push_back(vec, make_token(OP_PTR, empty));
		} else if (c == '.'){
			push_back(vec, make_token(OP_MEMBER_ACCESS, empty));
		} else if (c == '#'){
			while(next(src, length, &lex_index, &c) && is_valid_char(c));
			prev(src, &lex_index, &c);

			String_View temp_sv = sv_from_cstr(src, token_start + 1, lex_index + 1);
			TokenType temp_type = get_directive_from_str(temp_sv);
			if (temp_type == UNKNOWN) return;
			push_back(vec, make_token(temp_type, empty));
        } else if(is_numeric(c)) {
            TokenType temp_type = LITERAL_INT;

            while (true){
                if (!next(src, length, &lex_index, &c) || (!is_numeric(c) && c != '.')){
                    String_View temp_str = sv_from_cstr(src, token_start, lex_index);
                    push_back(vec, make_token(temp_type, temp_str));
                    break;
                    
                } else if (c == '.'){
                    if (temp_type == LITERAL_FLOAT){
                        return;
                    }

                    temp_type = LITERAL_FLOAT;
                }
                 
                
            }
            
        } else if (c == '\''){
            while(next(src, length, &lex_index, &c)) {
                if (is_newline(c)) return;

                if (c == '\'') {
                    String_View temp = sv_from_cstr(src, token_start + 1, lex_index);
                    push_back(vec, make_token(LITERAL_CHAR, temp));
                    break;  
                }
            }
        } else if(c == '\"'){
            while(next(src, length, &lex_index, &c)){
                if (is_newline(c)) return;

                if(c == '\"'){
                    String_View temp = sv_from_cstr(src, token_start + 1, lex_index);
                    push_back(vec, make_token(LITERAL_STRING, temp));
                    break;
                }
            }
        } else if (is_valid_start_char(c)) {
            while(next(src, length, &lex_index, &c) && is_valid_char(c));

            String_View temp_str = sv_from_cstr(src, token_start, lex_index);
            TokenType temp_type = get_token_type(temp_str);
            prev(src, &lex_index, &c);

            if (temp_type == IDENTIFIER){
                push_back(vec, make_token(IDENTIFIER, temp_str));
            } else {
                push_back(vec, make_token(temp_type, empty));
            }
        } else {
			return;
        }
    }
	push_back(vec, make_token(TOKEN_EOF, empty));
}


bool next(char* src, int length, int* index, char* c){
    if (++(*index) < length){
        *c = src[*index];

        if (*c == '\n'){
            line++;
            col = 0;
        } else {
            col++;
        }

        return true;
    }


    return false;
}

void prev(char* src, int* index, char* c){
    if (*c == '\n'){
        line--;
        col = 0;
    } else {
        col--;
    }

    *c = src[--(*index)];
}

Token make_token(TokenType type, String_View lexeme){
    return (Token) {
        .type = type,
        .lexeme = lexeme,
        .col = ccol,
        .line = cline,
    };
}

bool is_valid_start_char(char c){
    return is_alphabetical(c) || c == '_';
}

bool is_valid_char(char c){
    return is_valid_start_char(c) || is_numeric(c);
}

TokenType get_directive_from_str(String_View sv_dir){
		char directive[sv_dir.len+1];
		memcpy(directive, sv_dir.data, sv_dir.len);
		directive[sv_dir.len] = '\0';

		if (strcmp(directive, "import") == 0) return DIR_IMPORT;
		if (strcmp(directive, "asm") == 0) return DIR_ASM;
		return UNKNOWN;
}

TokenType get_token_type(String_View sv_kw){
    char keyword[sv_kw.len+1];
    memcpy(keyword, sv_kw.data, sv_kw.len);
    keyword[sv_kw.len] = '\0';
	if (strcmp(keyword, "return") == 0) return KW_RETURN;
	if (strcmp(keyword, "break") == 0) return KW_BREAK;
	if (strcmp(keyword, "cast") == 0) return KW_CAST;
	if (strcmp(keyword, "case") == 0) return KW_CASE;
	if (strcmp(keyword, "const") == 0) return KW_CONST;
	if (strcmp(keyword, "continue") == 0) return KW_CONTINUE;
	if (strcmp(keyword, "default") == 0) return KW_DEFAULT;
	if (strcmp(keyword, "enum") == 0) return KW_ENUM;
	if (strcmp(keyword, "false") == 0) return KW_FALSE;
	if (strcmp(keyword, "for") == 0) return KW_FOR;
	if (strcmp(keyword, "if") == 0) return KW_IF;
	if (strcmp(keyword, "else") == 0) return KW_ELSE;
	if (strcmp(keyword, "null") == 0) return KW_NULL;
	if (strcmp(keyword, "struct") == 0) return KW_STRUCT;
	if (strcmp(keyword, "switch") == 0) return KW_SWITCH;
	if (strcmp(keyword, "true") == 0) return KW_TRUE;
	if (strcmp(keyword, "while") == 0) return KW_WHILE;
    return IDENTIFIER;
}
