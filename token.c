#include "token.h"

char* cstr_from_token_type(TokenType type) {
    switch (type) {
        // Literals
        case LITERAL_INT:   return "LIT_INT";
        case LITERAL_FLOAT: return "LIT_FLOAT";
        case LITERAL_STRING:return "LIT_STRING";
        case LITERAL_CHAR:  return "LIT_CHAR";

        // Symbols
        case COMMA:               return "COMMA";
        case COLON:               return "COLON";
        case SEMI_COLON:          return "SEMI COLON";
        case DOUBLE_COLON:        return "DOUBLE COLON";
        case LEFT_PAREN:          return "LEFT PAREN";
        case RIGHT_PAREN:         return "RIGHT PAREN";
        case LEFT_BRACKET:        return "LEFT BRACE";
        case RIGHT_BRACKET:       return "RIGHT BRACE";
        case LEFT_SQUARE_BRACKET: return "LEFT SQUARE BRACKET";
        case RIGHT_SQUARE_BRACKET:return "RIGHT SQUARE BRACKET";
        case IDENTIFIER:          return "IDENTIFIER";

        // Declaration operators
        case OP_INFERENCE: return "INFERENCE";
        case OP_FUNC_RET:  return "ARROW";

        // Arithmetic operators
        case OP_ADD: return "ADD";
        case OP_SUB: return "SUB";
        case OP_MUL: return "MUL";
        case OP_DIV: return "DIV";
        case OP_MOD: return "MOD";

        // Bitwise operators
        case OP_BIT_SHIFT_LEFT:  return "BIT SHIFT LEFT";
        case OP_BIT_SHIFT_RIGHT: return "BIT SHIFT RIGHT";
        case OP_BIT_AND_ADDRESS: return "BIT AND / ADDRESS";
        case OP_BIT_XOR_NOT:     return "BIT XOR / NOT";
        case OP_BIT_OR:          return "BIT OR";

        // Logical operators
        case OP_BIN_LOGICAL_AND: return "LOGICAL AND";
        case OP_BIN_LOGICAL_OR:  return "LOGICAL OR";
        case OP_LOGICAL_NOT:     return "LOGICAL NOT";

        // Comparison operators
        case OP_BIN_EQUALS:         return "EQUALS";
        case OP_BIN_NOT_EQUALS:     return "NOT EQUALS";
        case OP_BIN_LESS:           return "LESS";
        case OP_BIN_LESS_EQUALS:    return "LESS EQUALS";
        case OP_BIN_GREATER:        return "GREATER";
        case OP_BIN_GREATER_EQUALS: return "GREATER EQUALS";

        // Assignment operators
        case OP_ASSIGN:     return "ASSIGN";
        case OP_ADD_ASSIGN: return "ADD ASSIGN";
        case OP_SUB_ASSIGN: return "SUB ASSIGN";
        case OP_MUL_ASSIGN: return "MUL ASSIGN";
        case OP_DIV_ASSIGN: return "DIV ASSIGN";
        case OP_MOD_ASSIGN: return "MOD ASSIGN";

        // Bitwise compound assignments
        case OP_BIT_AND_ASSIGN:         return "BIT AND ASSIGN";
        case OP_BIT_OR_ASSIGN:          return "BIT OR ASSIGN";
        case OP_BIT_XOR_ASSIGN:         return "BIT XOR ASSIGN";
        case OP_BIT_SHIFT_LEFT_ASSIGN:  return "BIT SHIFT LEFT ASSIGN";
        case OP_BIT_SHIFT_RIGHT_ASSIGN: return "BIT SHIFT RIGHT ASSIGN";

        // Pointer and member operators
        case OP_PTR:           return "PTR";
        case OP_MEMBER_ACCESS: return "MEMBER ACCESS";

        // Keywords
        case KW_IF:       return "IF";
        case KW_WHILE:    return "WHILE";
        case KW_FOR:      return "FOR";
        case KW_CAST:     return "CAST";
        case KW_CASE:     return "CASE";
        case KW_CONTINUE: return "CONTINUE";
        case KW_DEFAULT:  return "DEFAULT";
        case KW_ELSE:     return "ELSE";
        case KW_BREAK:    return "BREAK";
        case KW_NULL:     return "NULL";
        case KW_STRUCT:   return "STRUCT";
        case KW_ENUM:     return "ENUM";
        case KW_TRUE:     return "TRUE";
        case KW_FALSE:    return "FALSE";
        case KW_SWITCH:   return "SWITCH";
        case KW_CONST:    return "CONST";
        case KW_RETURN:   return "RETURN";

        // Directives
        case DIR_IMPORT: return "DIR_IMPORT";
        case DIR_ASM:    return "DIR_ASM";

        // Special tokens
        case UNKNOWN:   return "UNKNOWN";
        case TOKEN_EOF: return "EOF";

        default: return "INVALID TOKEN TYPE";
    }
}
