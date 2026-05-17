#ifndef _BC_PARSER_H
#define _BC_PARSER_H

#include <stdbool.h>

#include "bc_node.h"
#include "bc_lexer.h"
#include "bc_token.h"

#define BC_PARSE_MATCH(t_type, t_func) \
    do { \
        if (BC_Parser_Match(t_self, (t_type))) { \
            return t_func(t_self); \
        } \
    } while(0)

#define BC_NULL_PARSER_STATE ((BC_ParserState){0})

typedef struct BC_ParserState {
  
    BC_LexerState lexer_state;
    BC_Token current;
    BC_Token previous;

} BC_ParserState;

typedef struct BC_Parser {

    BC_Lexer* lexer;
    BC_Token current;
    BC_Token previous;
    bool has_error;
    bool panic_mode;

} BC_Parser;

BC_Parser* BC_Parser_New(BC_Lexer* t_lexer);
void BC_Parser_Free(BC_Parser* t_self);

BC_Token BC_Parser_Advance(BC_Parser* t_self);
BC_Token BC_Parser_Previous(BC_Parser* t_self);

BC_ParserState BC_Parser_SaveState(const BC_Parser* t_self);
void BC_Parser_RestoreState(BC_Parser* t_self, const BC_ParserState t_state);

void BC_Parser_ReportError(BC_Parser* t_self, const char* t_err_msg);

bool BC_Parser_Check(BC_Parser* t_self, BC_TokenType t_type);
bool BC_Parser_IsAtEnd(BC_Parser* t_self);

BC_Token BC_Parser_Peek(BC_Parser* t_self);

BC_Token BC_Parser_Consume(BC_Parser* t_self, BC_TokenType t_type, char* t_err_msg);
BC_Token BC_Parser_Consumes(BC_Parser* t_self, char* t_err_msg, int t_count, ...);

bool BC_Parser_Match(BC_Parser* t_self, BC_TokenType t_type);
bool BC_Parser_Matchs(BC_Parser* t_self, char* t_err_msg, int t_count, ...);

void BC_Parser_Synchronize(BC_Parser* t_self);

// parsing functions

bool BC_Parser_IsOperator(BC_TokenType t_type);

BC_Node* BC_Parser_Parse(BC_Parser* t_self);

BC_Node* BC_Parser_ParseStatement(BC_Parser* t_self);
BC_Node* BC_Parser_ParseStatementReduced(BC_Parser* t_self);

BC_Node* BC_Parser_ParseExpression(BC_Parser* t_self);
BC_Node* BC_Parser_ParseExpressionReduced(BC_Parser* t_self);

BC_Node* BC_Parser_ParseBlock(BC_Parser* t_self, BC_TokenType t_end_type, bool t_is_reduced);

BC_Node* BC_Parser_ParseNoop(BC_Parser* t_self);
BC_Node* BC_Parser_ParseLoop(BC_Parser* t_self);
BC_Node* BC_Parser_ParseSubCall(BC_Parser* t_self);
BC_Node* BC_Parser_ParseVarUse(BC_Parser* t_self);
BC_Node* BC_Parser_ParseOperation(BC_Parser* t_self);

BC_Node* BC_Parser_ParseInclude(BC_Parser* t_self);

BC_Node* BC_Parser_ParseDeclarations(BC_Parser* t_self);
BC_Node* BC_Parser_ParseTapeDecl(BC_Parser* t_self, BC_Token t_name, BC_Span t_span);
BC_Node* BC_Parser_ParseSubDecl(BC_Parser* t_self, BC_Token t_name, BC_Span t_span);
BC_Node* BC_Parser_ParseAliasDecl(BC_Parser* t_self, BC_Token t_name, BC_Span t_span);

#endif