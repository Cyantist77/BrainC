#ifndef _BC_LEX_H
#define _BC_LEX_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "bc_token.h"
#include "bc_location.h"

#define BC_LEX_ADVANCE_TOKEN(t_type, t_str) \
    BC_Lexer_AdvanceWithToken(t_self, BC_Token_Create(t_type, span, t_str))

#define BC_NULL_LEX_STATE ((BC_LexerState){0})

typedef struct BC_LexerState {

    char current_char;
    BC_Location location;

} BC_LexerState;

typedef struct BC_Lexer {

    const char* source;
    size_t source_length;

    char current_char;

    BC_Location location;

} BC_Lexer;

BC_Lexer* BC_Lexer_New(const char* t_source, const char* t_source_name);
void BC_Lexer_Free(BC_Lexer* t_self);

void BC_Lexer_Advance(BC_Lexer* t_self);
BC_Token BC_Lexer_AdvanceWithToken(BC_Lexer* t_self, BC_Token t_token);

BC_LexerState BC_Lexer_SaveState(const BC_Lexer* t_self);
void BC_Lexer_RestoreState(BC_Lexer* t_self, const BC_LexerState t_state);

const char* BC_Lexer_CurrentCharAsString(BC_Lexer* t_self);

void BC_Lexer_SkipWhiteSpaces(BC_Lexer* t_self);
void BC_Lexer_SkipSingleLineComment(BC_Lexer* t_self);
void BC_Lexer_SkipMultiLineComment(BC_Lexer* t_self);

char BC_Lexer_PeekNext(BC_Lexer* t_self);
bool BC_Lexer_PeekPair(BC_Lexer* t_self, const char t_first, const char t_second);

BC_Token BC_Lexer_CollectLitString(BC_Lexer* t_self, const char t_delimiter);
BC_Token BC_Lexer_CollectIdentifier(BC_Lexer* t_self);
BC_Token BC_Lexer_CollectLitNumber(BC_Lexer* t_self);

BC_Token BC_Lexer_GetNextToken(BC_Lexer* t_self);


#endif