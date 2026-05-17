#include "bc_token.h"

#include <stdlib.h>
#include <string.h>

BC_Token BC_Token_Create(BC_TokenType t_type, BC_Span t_span, const char* t_lexeme)
{
    BC_Token ret;

    ret.type = t_type;
    ret.err_msg = NULL;
    
    if (t_lexeme != NULL) ret.lexeme = strdup(t_lexeme);
    else ret.lexeme = NULL;

    ret.span = t_span;

    return ret;
}

void BC_Token_Destroy(BC_Token* t_self)
{
    if (t_self == NULL) return;

    if (t_self->lexeme) free((void*)t_self->lexeme);
    t_self->lexeme = NULL;

    if (t_self->err_msg) free((void*)t_self->err_msg);
    t_self->err_msg = NULL;
}

BC_Token BC_Token_CreateError(BC_Span t_span, const char* t_err_msg)
{
    BC_Token ret = BC_Token_Create(BC_TOKEN_TYPE_ERROR, t_span, NULL);
    if(t_err_msg != NULL) ret.err_msg = strdup(t_err_msg);
    return ret;
}

BC_Token BC_Token_CreateIdentifier(BC_Span t_span, const char* t_identifier)
{
    return BC_Token_Create(BC_TOKEN_TYPE_IDENTIFIER, t_span, t_identifier);
}

BC_Token BC_Token_CreateLitNumber(BC_Span t_span, const char* t_number)
{
    return BC_Token_Create(BC_TOKEN_TYPE_LIT_NUMBER, t_span, t_number);
}

BC_Token BC_Token_CreateLitString(BC_Span t_span, const char* t_string)
{
    return BC_Token_Create(BC_TOKEN_TYPE_LIT_STRING, t_span, t_string);
}

const char* BC_TokenTypeToText(BC_TokenType t_type)
{
    switch (t_type)
    {
        case BC_TOKEN_TYPE_UNDEFINED: return "<undefined>";
        case BC_TOKEN_TYPE_ERROR: return "<error>";

        case BC_TOKEN_TYPE_END_OF_STREAM: return "<end of stream>";
        case BC_TOKEN_TYPE_IDENTIFIER: return "<identifier>";

        // literals

        case BC_TOKEN_TYPE_LIT_NUMBER: return "<lit: number>";
        case BC_TOKEN_TYPE_LIT_STRING: return "<lit: string>";

        //operators

        case BC_TOKEN_TYPE_OP_SLOT_INC: return "<op: slot inc>";
        case BC_TOKEN_TYPE_OP_SLOT_DEC: return "<op: slot dec>";
        case BC_TOKEN_TYPE_OP_HEAD_INC: return "<op: head inc>";
        case BC_TOKEN_TYPE_OP_HEAD_DEC: return "<op: head dec>";

        case BC_TOKEN_TYPE_OP_SLOT_SET: return "<op: slot set>";
        case BC_TOKEN_TYPE_OP_SLOT_GET: return "<op: slot get>";
        case BC_TOKEN_TYPE_OP_HEAD_SET: return "<op: head set>";
        case BC_TOKEN_TYPE_OP_HEAD_GET: return "<op: head get>";

        case BC_TOKEN_TYPE_OP_SIZE_SET: return "<op: size set>";
        case BC_TOKEN_TYPE_OP_SIZE_GET: return "<op: size get>";

        // grouping

        case BC_TOKEN_TYPE_GP_BRACE_LEFT: return "<gp: brace left>";
        case BC_TOKEN_TYPE_GP_BRACE_RIGHT: return "<gp: brace right>";
        case BC_TOKEN_TYPE_GP_SQUARE_LEFT: return "<gp: square left>";
        case BC_TOKEN_TYPE_GP_SQUARE_RIGHT: return "<gp: square right>";
        
        // punctuation

        case BC_TOKEN_TYPE_PUNCT_AT: return "<punct: at>";
        case BC_TOKEN_TYPE_PUNCT_AND: return "<punct: and>";
        case BC_TOKEN_TYPE_PUNCT_HASH: return "<punct: hash>";
        case BC_TOKEN_TYPE_PUNCT_COLON: return "<punct: colon>";
        case BC_TOKEN_TYPE_PUNCT_SEMI_COLON: return "<punct: semi colon>";

        // others

        default: return "<error: frogoten type case>";
    }
    
    return "<error: unreachable>";
}