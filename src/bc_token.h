#ifndef _BC_TOKEN_H
#define _BC_TOKEN_H

#include "bc_span.h"

#define BC_NULL_TOKEN ((BC_Token){0})

typedef enum BC_TokenType {

    BC_TOKEN_TYPE_UNDEFINED = 0,
    BC_TOKEN_TYPE_ERROR,

    BC_TOKEN_TYPE_END_OF_STREAM,
    
    BC_TOKEN_TYPE_IDENTIFIER,
    
    BC_TOKEN_TYPE_LIT_NUMBER,
    BC_TOKEN_TYPE_LIT_STRING,

    // operations
    BC_TOKEN_TYPE_OP_SLOT_INC,
    BC_TOKEN_TYPE_OP_SLOT_DEC,
    BC_TOKEN_TYPE_OP_HEAD_INC,
    BC_TOKEN_TYPE_OP_HEAD_DEC,

    BC_TOKEN_TYPE_OP_SLOT_SET,
    BC_TOKEN_TYPE_OP_SLOT_GET,
    BC_TOKEN_TYPE_OP_HEAD_SET,
    BC_TOKEN_TYPE_OP_HEAD_GET,

    BC_TOKEN_TYPE_OP_SIZE_SET,
    BC_TOKEN_TYPE_OP_SIZE_GET,

    // groupings
    BC_TOKEN_TYPE_GP_BRACE_LEFT,
    BC_TOKEN_TYPE_GP_BRACE_RIGHT,
    BC_TOKEN_TYPE_GP_SQUARE_LEFT,
    BC_TOKEN_TYPE_GP_SQUARE_RIGHT,

    // punctuations
    BC_TOKEN_TYPE_PUNCT_AT,
    BC_TOKEN_TYPE_PUNCT_AND,
    BC_TOKEN_TYPE_PUNCT_HASH,
    BC_TOKEN_TYPE_PUNCT_COLON,
    BC_TOKEN_TYPE_PUNCT_SEMI_COLON,

    BC_TOKEN_TYPE_COUNT,

} BC_TokenType;

typedef struct BC_Token {

    BC_TokenType type;

    BC_Span span;

    const char* lexeme;
    const char* err_msg;

} BC_Token;

BC_Token BC_Token_Create(BC_TokenType t_type, BC_Span t_span, const char* t_lexeme);
void BC_Token_Destroy(BC_Token* t_self);

BC_Token BC_Token_CreateError(BC_Span t_span, const char* t_err_msg);

BC_Token BC_Token_CreateIdentifier(BC_Span t_span, const char* t_identifier);

BC_Token BC_Token_CreateLitNumber(BC_Span t_span, const char* t_number);
BC_Token BC_Token_CreateLitString(BC_Span t_span, const char* t_string);

const char* BC_TokenTypeToText(BC_TokenType t_type);

#endif