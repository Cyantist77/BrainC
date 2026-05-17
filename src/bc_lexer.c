#include "bc_lexer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

BC_Lexer* BC_Lexer_New(const char* t_source, const char* t_source_name)
{
    BC_Lexer* ret = (BC_Lexer*)malloc(sizeof(BC_Lexer));
    if (ret == NULL) return NULL;

    ret->source = t_source;
    ret->source_length = strlen(t_source);

    ret->location = BC_Location_Create(t_source_name);

    ret->current_char = '\0';

    if (ret->source_length > 0)
    {
        ret->current_char = t_source[0];
        ret->location.index = 0;
    }
    else
    {
        ret->location.index = 0;
        ret->current_char = '\0';
    }

    return ret;
}

void BC_Lexer_Free(BC_Lexer* t_self)
{
    if (t_self == NULL) return;
    BC_Location_Destroy(&t_self->location);
    t_self->current_char = '\0';
    t_self->source_length = 0;
}

void BC_Lexer_Advance(BC_Lexer* t_self)
{
    if (t_self == NULL) return;

    BC_Location_Advance(&t_self->location, t_self->current_char);

    if (t_self->location.index >= t_self->source_length)
    {
        t_self->current_char = '\0';
    }
    else
    {
        t_self->current_char = t_self->source[t_self->location.index];
    }
}

BC_Token BC_Lexer_AdvanceWithToken(BC_Lexer* t_self, BC_Token t_token)
{
    BC_Lexer_Advance(t_self);
    BC_Span_SetPositionEnd(&t_token.span, t_self->location);
    return t_token;
}

BC_LexerState BC_Lexer_SaveState(const BC_Lexer* t_self)
{
    if (t_self == NULL) return BC_NULL_LEX_STATE;
    BC_LexerState ret;
    ret.current_char = t_self->current_char;
    ret.location = t_self->location;
    return ret;
}

void BC_Lexer_RestoreState(BC_Lexer* t_self, BC_LexerState t_state)
{
    if (t_self == NULL) return;
    t_self->current_char = t_state.current_char;
    t_self->location = t_state.location;
}

const char* BC_Lexer_CurrentCharAsString(BC_Lexer* t_self)
{
    if (t_self == NULL) return "";
    char* ret = calloc(2, sizeof(char));
    ret[0] = t_self->current_char;
    ret[1] = '\0';
    return ret;
}

void BC_Lexer_SkipWhiteSpaces(BC_Lexer* t_self)
{
    if (t_self == NULL) return;

    while (t_self->current_char != '\0' && isspace(t_self->current_char))
        BC_Lexer_Advance(t_self);
}


void BC_Lexer_SkipSingleLineComment(BC_Lexer* t_self)
{
    if (t_self == NULL) return;

    BC_Lexer_Advance(t_self);
    BC_Lexer_Advance(t_self);

    while (t_self->current_char != '\0' && t_self->current_char != '\n')
        BC_Lexer_Advance(t_self);
}

void BC_Lexer_SkipMultiLineComment(BC_Lexer* t_self)
{
    BC_Lexer_Advance(t_self);
    BC_Lexer_Advance(t_self);
    int comment_count = 1;

    while (t_self->current_char != '\0')
    {
        if (BC_Lexer_PeekPair(t_self, '/', '*'))
        {
            BC_Lexer_Advance(t_self);
            BC_Lexer_Advance(t_self);
            comment_count++;
        }
        
        if (BC_Lexer_PeekPair(t_self, '*', '/'))
        {
            comment_count--;
            BC_Lexer_Advance(t_self);
            BC_Lexer_Advance(t_self);

            if(comment_count == 0) return;
            else continue;
        }

        BC_Lexer_Advance(t_self);
    }      
}

char BC_Lexer_PeekNext(BC_Lexer* t_self)
{
    if (t_self == NULL) return '\0';
    const size_t index = t_self->location.index + 1;
    return (index >= t_self->source_length) ? '\0' : t_self->source[index];
}

bool BC_Lexer_PeekPair(BC_Lexer* t_self, const char t_first, const char t_second)
{
    if (t_self == NULL) return false;
    const size_t index = t_self->location.index + 1;
    if (index >= t_self->source_length) return false;
    return t_first == t_self->source[index - 1] && t_second == t_self->source[index];
}

BC_Token BC_Lexer_CollectIdentifier(BC_Lexer* t_self)
{
    if (t_self == NULL) return BC_NULL_TOKEN;

    const BC_Location start_loc = t_self->location;

    BC_Span span = BC_Span_Create(t_self->location.source_name);
    BC_Span_SetPositionStart(&span, start_loc);

    while (t_self->current_char != '\0' && (isalnum(t_self->current_char) || t_self->current_char == '_'))
    {
        BC_Lexer_Advance(t_self);
    }
    
    BC_Span_SetPositionEnd(&span, t_self->location);

    const size_t lenght = t_self->location.index - start_loc.index;
    char* final_lexeme = malloc(lenght + 1);

    if (final_lexeme == NULL)
    {
        return BC_Token_CreateError(span, "Out of memory");
    }

    strncpy(final_lexeme, &t_self->source[start_loc.index], lenght);
    final_lexeme[lenght] = '\0';

    BC_Token token = BC_Token_CreateIdentifier(span, final_lexeme);

    free(final_lexeme);
    return token;
}

BC_Token BC_Lexer_CollectLitString(BC_Lexer* t_self, const char t_delimiter)
{
    if (t_self == NULL) return BC_NULL_TOKEN;

    const BC_Location start_loc = t_self->location;

    BC_Span span = BC_Span_Create(t_self->location.source_name);
    BC_Span_SetPositionStart(&span, start_loc);

    BC_Lexer_Advance(t_self);

    const size_t max_lenght = strlen(&t_self->source[t_self->location.index]);
    char* final_lexeme = malloc(max_lenght + 1);

    if (final_lexeme == NULL)
    {
        BC_Span_SetPositionEnd(&span, t_self->location);
        return BC_Token_CreateError(span, "Out of memory");
    }

    size_t write_index = 0;

    while (t_self->current_char != '\0' && t_self->current_char != t_delimiter)
    {
        if (t_self->current_char == '\\')
        {
            BC_Lexer_Advance(t_self);

            switch (t_self->current_char)
            {
                case 'n': final_lexeme[write_index++]  = '\n'; break;
                case 't': final_lexeme[write_index++]  = '\t'; break;
                case 'r': final_lexeme[write_index++]  = '\r'; break;
                case '\\': final_lexeme[write_index++] = '\\'; break;
                case '"': final_lexeme[write_index++]  = '"'; break;
                case '\'': final_lexeme[write_index++] = '\''; break;
                default: final_lexeme[write_index++]   = t_self->current_char; break;
            }
        }
        else
        {
            final_lexeme[write_index++] = t_self->current_char;
        }
    
        BC_Lexer_Advance(t_self);
    }
    
    if (t_self->current_char == '\0')
    {
        free(final_lexeme);
        return BC_Token_CreateError(span, "Unexpected end of stream.");
    }

    final_lexeme[write_index] = '\0';
    BC_Lexer_Advance(t_self);

    BC_Span_SetPositionEnd(&span, t_self->location);

    const BC_Token token = BC_Token_CreateLitString(span, final_lexeme);
    free(final_lexeme);
    return token;
}

BC_Token BC_Lexer_CollectLitNumber(BC_Lexer* t_self)
{
    if (t_self == NULL) return BC_NULL_TOKEN;

    const BC_Location start_loc = t_self->location;

    BC_Span span = BC_Span_Create(t_self->location.source_name);
    BC_Span_SetPositionStart(&span, start_loc);

    uint32_t dot_count = 0;
    uint32_t x_count = 0;

    while (t_self->current_char != '\0' && 
        (isxdigit(t_self->current_char) || t_self->current_char == 'x' || t_self->current_char == '.'))
    {
        if (t_self->current_char == 'x') x_count++;
        if (t_self->current_char == '.') dot_count++;
        BC_Lexer_Advance(t_self);
    }

    BC_Span_SetPositionEnd(&span, t_self->location);

    if (dot_count > 1)
    {
        return BC_Token_CreateError(span, "Invalid number format: too many decimal points.");
    }

    if (x_count > 1 && t_self->source[start_loc.index] != 'x')
    {
        return BC_Token_CreateError(span, "Invalid hexadecimal format: repeating 'x'.");
    }

    const size_t lenght = t_self->location.index - start_loc.index;
    char* final_lexeme = malloc(lenght + 1);

    if (final_lexeme == NULL)
    {
        const BC_Token token = BC_Token_CreateError(span, "Out of memory");
        return token;
    }

    memcpy(final_lexeme, &t_self->source[start_loc.index], lenght);
    final_lexeme[lenght] = '\0';

    const BC_Token token = BC_Token_CreateLitNumber(span, final_lexeme);
    free(final_lexeme);
    return token;
}

BC_Token BC_Lexer_GetNextToken(BC_Lexer* t_self)
{
    while (t_self->current_char != '\0')
    {
        if (isspace(t_self->current_char))
        {
            BC_Lexer_SkipWhiteSpaces(t_self);
            continue;
        }
    
        if (BC_Lexer_PeekPair(t_self, '/', '/'))
        {
            BC_Lexer_SkipSingleLineComment(t_self);
            continue;
        }

        if (BC_Lexer_PeekPair(t_self, '/', '*'))
        {
            BC_Lexer_SkipMultiLineComment(t_self);
            continue;
        }

        BC_Span span = BC_Span_Create(t_self->location.source_name);
        BC_Span_SetPositionStart(&span, t_self->location);

        if (BC_Lexer_PeekPair(t_self, '>', '>'))
        {
            BC_Lexer_Advance(t_self);
            return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_OP_HEAD_INC, ">>");
        }
            
        if (BC_Lexer_PeekPair(t_self, '<', '<'))
        {
            BC_Lexer_Advance(t_self);
            return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_OP_HEAD_DEC, "<<");
        }

        if (BC_Lexer_PeekPair(t_self, '+', '+'))
        {
            BC_Lexer_Advance(t_self);
            return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_OP_SLOT_INC, "++");
        }

        if (BC_Lexer_PeekPair(t_self, '-', '-'))
        {
            BC_Lexer_Advance(t_self);
            return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_OP_SLOT_DEC, "--");
        }

        if (BC_Lexer_PeekPair(t_self, '=', '>'))
        {
            BC_Lexer_Advance(t_self);
            return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_OP_HEAD_SET, "=>");
        }
        
        if (BC_Lexer_PeekPair(t_self, '<', '='))
        {
            BC_Lexer_Advance(t_self);
            return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_OP_HEAD_GET, "<=");
        }

        if (BC_Lexer_PeekPair(t_self, '~', '>'))
        {
            BC_Lexer_Advance(t_self);
            return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_OP_SLOT_SET, "~>");
        }

        if (BC_Lexer_PeekPair(t_self, '<', '~'))
        {
            BC_Lexer_Advance(t_self);
            return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_OP_SLOT_GET, "<~");
        }

        if (BC_Lexer_PeekPair(t_self, '?', '>'))
        {
            BC_Lexer_Advance(t_self);
            return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_OP_SIZE_SET, "?>");
        }

        if (BC_Lexer_PeekPair(t_self, '<', '?'))
        {
            BC_Lexer_Advance(t_self);
            return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_OP_SIZE_GET, "<?");
        }

        if (isalpha(t_self->current_char) || t_self->current_char == '_')
            return BC_Lexer_CollectIdentifier(t_self);

        if (isdigit(t_self->current_char))
            return BC_Lexer_CollectLitNumber(t_self);

        if (t_self->current_char == '"')
            return BC_Lexer_CollectLitString(t_self, '"');

        const char init_char = t_self->current_char;
        const char next_char = BC_Lexer_PeekNext(t_self);
    
        switch (t_self->current_char)
        {
            case '{': return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_GP_BRACE_LEFT, "{");
            case '}': return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_GP_BRACE_RIGHT, "}");
            case '[': return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_GP_SQUARE_LEFT, "[");
            case ']': return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_GP_SQUARE_RIGHT, "]");

            case '@': return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_PUNCT_AT,         "@");
            case '&': return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_PUNCT_AND,        "&");
            case '#': return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_PUNCT_HASH,       "#");
            case ':': return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_PUNCT_COLON,      ":");
            case ';': return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_PUNCT_SEMI_COLON, ";");

            default: break;
        }

        const char* current_str = BC_Lexer_CurrentCharAsString(t_self);
        return BC_LEX_ADVANCE_TOKEN(BC_TOKEN_TYPE_UNDEFINED, current_str);
    }

    BC_Span span = BC_Span_Create(t_self->location.source_name);
    BC_Span_SetPositionStart(&span, t_self->location);
    BC_Span_SetPositionEnd(&span, t_self->location);

    BC_Token token = BC_Token_Create(BC_TOKEN_TYPE_END_OF_STREAM, span, "<eof>");
    return BC_Lexer_AdvanceWithToken(t_self, token);
}