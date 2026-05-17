#include "bc_parser.h"

#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "bc_span.h"

BC_Parser* BC_Parser_New(BC_Lexer* t_lexer)
{
    BC_Parser* ret = (BC_Parser*)malloc(sizeof(BC_Parser));

    ret->lexer = t_lexer;
    ret->current = BC_NULL_TOKEN;
    BC_Parser_Advance(ret);

    return ret;
}

void BC_Parser_Free(BC_Parser* t_self)
{
    if (t_self == NULL) return;
    BC_Lexer_Free(t_self->lexer);
}

BC_Token BC_Parser_Advance(BC_Parser* t_self)
{
    BC_Token old_current = t_self->current;
    BC_Token next = BC_Lexer_GetNextToken(t_self->lexer);

    if (next.type == BC_TOKEN_TYPE_ERROR)
        BC_Parser_ReportError(t_self, next.err_msg);

    t_self->previous = old_current;
    t_self->current = next;

    return t_self->previous;
}

BC_Token BC_Parser_Previous(BC_Parser* t_self)
{
    if (t_self == NULL) return BC_NULL_TOKEN;
    else return t_self->previous;
}

BC_ParserState BC_Parser_SaveState(const BC_Parser* t_self)
{
    if (t_self == NULL) return BC_NULL_PARSER_STATE;
    BC_ParserState state;

    state.lexer_state = BC_Lexer_SaveState(t_self->lexer);
    state.current = t_self->current;
    state.previous = t_self->previous;

    return state;
}

void BC_Parser_RestoreState(BC_Parser* t_self, const BC_ParserState t_state)
{
    if (t_self == NULL) return;
    BC_Lexer_RestoreState(t_self->lexer, t_state.lexer_state);
    t_self->current = t_state.current;
    t_self->previous = t_state.previous;
}

void BC_Parser_ReportError(BC_Parser* t_self, const char* t_err_msg)
{
    if (t_self == NULL) return;

    t_self->has_error = true;
    t_self->panic_mode = true;

    const BC_Token token = t_self->current;
    const uint32_t line = token.span.start.line + 1;
    const uint32_t col = token.span.start.column + 1;
    const char* source = token.span.source_name;

    fprintf(stderr,
        "Parsing Error\n  File '%s', line %d, column %d\n    %s got (type: %s, lexeme: '%s')\n",
        source, line, col, t_err_msg, BC_TokenTypeToText(token.type), token.lexeme ? token.lexeme : "<null>"
    );
}

bool BC_Parser_Check(BC_Parser* t_self, BC_TokenType t_type)
{
    if (BC_Parser_IsAtEnd(t_self)) return false;
    else return BC_Parser_Match(t_self, t_type);
}

bool BC_Parser_IsAtEnd(BC_Parser* t_self)
{
    return BC_Parser_Match(t_self, BC_TOKEN_TYPE_END_OF_STREAM);
}

BC_Token BC_Parser_Peek(BC_Parser* t_self)
{
    if (t_self == NULL) return BC_NULL_TOKEN;
    else return t_self->current;
}

BC_Token BC_Parser_Consume(BC_Parser* t_self, BC_TokenType t_type, char* t_err_msg)
{
    if(BC_Parser_Match(t_self, t_type)) return BC_Parser_Advance(t_self);
    BC_Parser_ReportError(t_self, t_err_msg);
    return BC_Parser_Peek(t_self);
}

BC_Token BC_Parser_Consumes(BC_Parser* t_self, char* t_err_msg, int t_count, ...)
{
    va_list args;
    va_start(args, t_count);

    for (int index = 0; index < t_count; index++)
    {
        const BC_TokenType type = va_arg(args, BC_TokenType);
        if (BC_Parser_Match(t_self, type)) return BC_Parser_Advance(t_self);
    }

    va_end(args);

    BC_Parser_ReportError(t_self, t_err_msg);
    return BC_Parser_Peek(t_self);
}

bool BC_Parser_Match(BC_Parser* t_self, BC_TokenType t_type)
{
    return BC_Parser_Peek(t_self).type == t_type;
}

bool BC_Parser_Matchs(BC_Parser* t_self, char* t_err_msg, int t_count, ...)
{
    va_list args;
    va_start(args, t_count);

    for (int index = 0; index < t_count; index++)
    {
        const BC_TokenType type = va_arg(args, BC_TokenType);
        if (BC_Parser_Match(t_self, type)) return true;
    }

    va_end(args);
    return false;
}

bool BC_Parser_IsOperator(BC_TokenType t_type)
{
    switch (t_type)
    {
        case BC_TOKEN_TYPE_OP_SLOT_INC:
        case BC_TOKEN_TYPE_OP_SLOT_DEC:
        case BC_TOKEN_TYPE_OP_HEAD_INC:
        case BC_TOKEN_TYPE_OP_HEAD_DEC:
        case BC_TOKEN_TYPE_OP_SLOT_SET:
        case BC_TOKEN_TYPE_OP_SLOT_GET:
        case BC_TOKEN_TYPE_OP_HEAD_SET:
        case BC_TOKEN_TYPE_OP_HEAD_GET:
        case BC_TOKEN_TYPE_OP_SIZE_SET:
        case BC_TOKEN_TYPE_OP_SIZE_GET:
            return true;

        default: return false;
    }

    return false;
}

void BC_Parser_Synchronize(BC_Parser* t_self)
{
    if (t_self == NULL) return;

    BC_Parser_Advance(t_self);

    t_self->panic_mode = false;

    while (!BC_Parser_IsAtEnd(t_self))
    {
        if (t_self->previous.type == BC_TOKEN_TYPE_PUNCT_SEMI_COLON) return;

        switch (BC_Parser_Peek(t_self).type)
        {
            case BC_TOKEN_TYPE_GP_BRACE_RIGHT:   
            case BC_TOKEN_TYPE_GP_SQUARE_RIGHT:         
            case BC_TOKEN_TYPE_PUNCT_AND:
                return;

            default:
                break;
        }

        BC_Parser_Advance(t_self);
    }
}

// parsing functions

BC_Node* BC_Parser_Parse(BC_Parser* t_self)
{
    if (t_self == NULL) return NULL;

    const BC_Span start_span = t_self->current.span;

    uint32_t capacity = 16;
    uint32_t count = 0;
    BC_Node** declarations = malloc(sizeof(BC_Node*) * capacity);
    if (!declarations) return NULL;

    while (!BC_Parser_IsAtEnd(t_self))
    {
        BC_Node* node = BC_Parser_ParseStatement(t_self);

        if (node != NULL)
        {
            declarations[count++] = node;

            if (count >= capacity)
            {
                capacity *= 2;
                declarations = realloc(declarations, sizeof(BC_Node*) * capacity);
            }
        }
        else
        {
            BC_Parser_Synchronize(t_self);
        }
    }

    const BC_Span total_span = BC_Span_Union(start_span, t_self->previous.span);
    return BC_Node_NewProgram(total_span, count, declarations);
}

BC_Node* BC_Parser_ParseStatement(BC_Parser* t_self)
{
    if (t_self == NULL) return NULL;

    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON))
        return BC_Parser_ParseNoop(t_self);

    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_PUNCT_HASH))
        return BC_Parser_ParseInclude(t_self);

    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_PUNCT_AND)) 
    {
        BC_ParserState state = BC_Parser_SaveState(t_self);
        BC_Parser_Advance(t_self);
        
        if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_IDENTIFIER))
        {
            BC_Parser_Advance(t_self);
            BC_TokenType third_type = t_self->current.type;
            BC_Parser_RestoreState(t_self, state);

            if (third_type == BC_TOKEN_TYPE_PUNCT_COLON)
                return BC_Parser_ParseDeclarations(t_self);
            
            if (third_type == BC_TOKEN_TYPE_GP_SQUARE_LEFT)
                return BC_Parser_ParseLoop(t_self);
        }
        else
        {
            BC_Parser_RestoreState(t_self, state);
        }

        return BC_Parser_ParseOperation(t_self);
    }

    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_PUNCT_AT)) 
        return BC_Parser_ParseSubCall(t_self);

    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_LIT_NUMBER))
        return BC_Parser_ParseOperation(t_self);

    BC_Parser_ReportError(t_self, "Unexpected token. Expected '&', '@' or a number.");
    return NULL;
}

BC_Node* BC_Parser_ParseStatementReduced(BC_Parser* t_self)
{
    BC_Node* node = BC_Parser_ParseExpressionReduced(t_self);
    return node;
}

BC_Node* BC_Parser_ParseExpressionReduced(BC_Parser* t_self)
{
    //if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON))
    //    return BC_Parser_ParseNoop(t_self);

    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_PUNCT_AT))
        return BC_Parser_ParseSubCall(t_self);

    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_LIT_NUMBER))
        return BC_Parser_ParseOperation(t_self);

    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_PUNCT_AND))
    {   
        BC_ParserState state = BC_Parser_SaveState(t_self);
        BC_Parser_Advance(t_self);
        
        if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_IDENTIFIER))
        {
            BC_Token target_name = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_IDENTIFIER, "Expected identifier.");

            BC_TokenType next_type = t_self->current.type;

            if (next_type == BC_TOKEN_TYPE_PUNCT_COLON)
            {
                BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_COLON, "Expected ':' identifier.");
                return BC_Parser_ParseAliasDecl(t_self, target_name, target_name.span);
            }
                
            BC_Parser_RestoreState(t_self, state);

            if (next_type == BC_TOKEN_TYPE_GP_SQUARE_LEFT)
                return BC_Parser_ParseLoop(t_self);
            
            if (BC_Parser_IsOperator(next_type))
                return BC_Parser_ParseOperation(t_self);
        }
        else 
        {
            BC_Parser_RestoreState(t_self, state);
        }

        BC_Node* node = BC_Parser_ParseVarUse(t_self);
        BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON, "Expected ';' expression.");
        return node;
    }

    BC_Parser_ReportError(t_self, "Expected expression (sub-call, loop, operation, or variable).");
    return NULL;
}

BC_Node* BC_Parser_ParseExpression(BC_Parser* t_self)
{
    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_PUNCT_AND))
        return BC_Parser_ParseDeclarations(t_self);
    
    return BC_Parser_ParseExpressionReduced(t_self);
}

BC_Node* BC_Parser_ParseBlock(BC_Parser* t_self, BC_TokenType t_end_type, bool t_is_reduced)
{
    const BC_Span start_span = t_self->current.span;
    
    uint32_t capacity = 8;
    uint32_t count = 0;
    BC_Node** stmts = malloc(sizeof(BC_Node*) * capacity);
    if (!stmts) return NULL;

    while (!BC_Parser_Check(t_self, t_end_type) && !BC_Parser_IsAtEnd(t_self)) 
    {
        BC_Node* stmt = t_is_reduced ? 
            BC_Parser_ParseStatementReduced(t_self) :
            BC_Parser_ParseStatement(t_self);

        if (stmt != NULL)
        {
            if (count >= capacity)
            {
                capacity *= 2;
                BC_Node** new_stmts = realloc(stmts, sizeof(BC_Node*) * capacity);
                if (!new_stmts) break;
                stmts = new_stmts;
            }
            stmts[count++] = stmt;
        }
        else 
        {   
            BC_Parser_Synchronize(t_self);
        }
    }

    BC_Token end_tok = BC_Parser_Consume(t_self, t_end_type, "Expected end of block.");
    return BC_Node_NewBlock(start_span, count, stmts);
}

BC_Node* BC_Parser_ParseNoop(BC_Parser* t_self)
{
    BC_Token semi = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON, "Expected ';' for empty statement.");
    return BC_Node_NewNoOp(semi.span);
}

BC_Node* BC_Parser_ParseLoop(BC_Parser* t_self)
{
    BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_AND, "Expected '&'.");
    BC_Token tape_token = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_IDENTIFIER, "Expected tape name.");

    BC_Parser_Consume(t_self, BC_TOKEN_TYPE_GP_SQUARE_LEFT, "Expected '['.");

    BC_Node* body = BC_Parser_ParseBlock(t_self, BC_TOKEN_TYPE_GP_SQUARE_RIGHT, true);

    if (body == NULL) return NULL;

    
    BC_Token semi = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON, "Expected ';' after loop.");

    const BC_Span total_span = BC_Span_Union(tape_token.span, semi.span);
    return BC_Node_NewLoop(total_span, strdup(tape_token.lexeme), body);
}

BC_Node* BC_Parser_ParseSubCall(BC_Parser* t_self)
{
    BC_Token at_token = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_AT, "Expected '@'.");
    
    BC_Token name = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_IDENTIFIER, "Expected sub-program name.");
    
    BC_Token semi = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON, "Expected ';' after sub-call.");
    
    BC_Span span = BC_Span_Union(at_token.span, semi.span);
    return BC_Node_NewSubCall(span, name.lexeme);
}

BC_Node* BC_Parser_ParseOperation(BC_Parser* t_self)
{
    BC_Node* left = NULL;

    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_LIT_NUMBER))
    {
        BC_Token tok = BC_Parser_Advance(t_self);
        left = BC_Node_NewLiteral(tok.span, atoll(tok.lexeme));
    }
    else
    {
        left = BC_Parser_ParseVarUse(t_self);
    }

    if (left == NULL)
    {
        BC_Parser_ReportError(t_self, "Expected operator");
        return NULL;
    }

    BC_Token op_tok = BC_Parser_Advance(t_self);
    BC_OperationType op_type = BC_OPERATION_TYPE_UNDEFIED;

    switch (op_tok.type)
    {
        case BC_TOKEN_TYPE_OP_SLOT_INC: op_type = BC_OPERATION_TYPE_SLOT_INC; break;
        case BC_TOKEN_TYPE_OP_SLOT_DEC: op_type = BC_OPERATION_TYPE_SLOT_DEC; break;
        case BC_TOKEN_TYPE_OP_HEAD_INC: op_type = BC_OPERATION_TYPE_HEAD_INC; break;
        case BC_TOKEN_TYPE_OP_HEAD_DEC: op_type = BC_OPERATION_TYPE_HEAD_DEC; break;

        case BC_TOKEN_TYPE_OP_SLOT_SET: op_type = BC_OPERATION_TYPE_SLOT_SET; break;
        case BC_TOKEN_TYPE_OP_SLOT_GET: op_type = BC_OPERATION_TYPE_SLOT_GET; break;
        case BC_TOKEN_TYPE_OP_HEAD_SET: op_type = BC_OPERATION_TYPE_HEAD_SET; break;
        case BC_TOKEN_TYPE_OP_HEAD_GET: op_type = BC_OPERATION_TYPE_HEAD_GET; break;

        case BC_TOKEN_TYPE_OP_SIZE_SET: op_type = BC_OPERATION_TYPE_SIZE_SET; break;
        case BC_TOKEN_TYPE_OP_SIZE_GET: op_type = BC_OPERATION_TYPE_SIZE_GET; break;

        default:
            BC_Parser_ReportError(t_self, "Expected a valid operator.");
            return NULL; 
    };

    BC_Node* right = BC_Parser_ParseVarUse(t_self);

    if (right == NULL)
    {
        BC_Parser_ReportError(t_self, "Expected a variable after the operator.");
        return NULL;
    }

    BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON, "Expected ';' after operation.");

    const BC_Span final_span = BC_Span_Union(left->span, right->span);
    return BC_Node_NewOperation(final_span, op_type, left, right);
}

BC_Node* BC_Parser_ParseInclude(BC_Parser* t_self)
{
    if (t_self == NULL) return NULL;

    BC_Token hash_tok = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_HASH, "Expected '#' for include");
    BC_Node* node = NULL;

    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_IDENTIFIER))
    {
        BC_Token lib_name = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_IDENTIFIER, "Expected identifier for c include.");
        node = BC_Node_NewInclude(BC_Span_Union(hash_tok.span, lib_name.span), lib_name.lexeme, false);
    }
    else if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_LIT_STRING))
    {
        BC_Token lib_path = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_LIT_STRING, "Expected string for script include.");
        node = BC_Node_NewInclude(BC_Span_Union(hash_tok.span, lib_path.span), lib_path.lexeme, true);
    }
    else
    {
        BC_Parser_ReportError(t_self, "Expected identifier or string after '#'.");
        return NULL;
    }

    BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON, "Expected ';' after include statement.");

    return node;
}

BC_Node* BC_Parser_ParseVarUse(BC_Parser* t_self)
{
    if (t_self == NULL) return NULL;

    BC_Token and_tok = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_AND, "Expected '&' for variable use.");
    BC_Token name_tok = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_IDENTIFIER, "Expected identifier after '&'.");
    //BC_Token semi = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON, "Expected ';' after var use.");
    BC_Span total_span = BC_Span_Union(and_tok.span, name_tok.span);
    return BC_Node_NewVarUse(total_span, name_tok.lexeme);
}

BC_Node* BC_Parser_ParseDeclarations(BC_Parser* t_self)
{
    if (t_self == NULL) return NULL;
    
    const BC_Span start_span = t_self->current.span;

    BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_AND, "Expected '&'.");
    BC_Token res_name = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_IDENTIFIER, "Expected name.");
    BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_COLON, "Expected ':'.");

    const BC_TokenType next_type = t_self->current.type;

    switch (next_type)
    {            
        case BC_TOKEN_TYPE_GP_SQUARE_LEFT:
            return BC_Parser_ParseTapeDecl(t_self, res_name, start_span);
            
        case BC_TOKEN_TYPE_GP_BRACE_LEFT:
            return BC_Parser_ParseSubDecl(t_self, res_name, start_span);
            
        case BC_TOKEN_TYPE_PUNCT_AND:
            return BC_Parser_ParseAliasDecl(t_self, res_name, start_span);

        default:
            BC_Parser_ReportError(t_self, "Unexpected token in declaration. Expected number, '[', '{' or '&'.");
            return NULL;
    }
}

BC_Node* BC_Parser_ParseTapeDecl(BC_Parser* t_self, BC_Token t_name, BC_Span t_span)
{
    if (t_self == NULL) return NULL;

    BC_Parser_Consume(t_self, BC_TOKEN_TYPE_GP_SQUARE_LEFT, "Expected '[' for tape size.");
    
    size_t tape_size = 0;
    char* string_data = NULL;


    if (BC_Parser_Check(t_self, BC_TOKEN_TYPE_LIT_STRING))
    {
        BC_Token size_token = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_LIT_STRING, "Expected a string for tape size.");
        tape_size = strlen(size_token.lexeme);
        string_data = strdup(size_token.lexeme);
    }
    else
    {
        BC_Token size_token = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_LIT_NUMBER, "Expected a number for tape size.");
        tape_size = (size_t)atoll(size_token.lexeme);
    }

    BC_Parser_Consume(t_self, BC_TOKEN_TYPE_GP_SQUARE_RIGHT, "Expected ']' after tape size.");

    BC_Token semi = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON, "Expected ';' after tape declaration.");

    const BC_Span total_span = BC_Span_Union(t_span, semi.span);

    return BC_Node_NewTapeDecl(total_span, t_name.lexeme, tape_size, string_data);
}

BC_Node* BC_Parser_ParseSubDecl(BC_Parser* t_self, BC_Token t_name, BC_Span t_start)
{
    if (t_self == NULL) return NULL;

    BC_Parser_Consume(t_self, BC_TOKEN_TYPE_GP_BRACE_LEFT, "Expected '{' to start subroutine body.");
    
    BC_Node* body = BC_Parser_ParseBlock(t_self, BC_TOKEN_TYPE_GP_BRACE_RIGHT, true);
    
    if (body == NULL)
    {
        BC_Parser_ReportError(t_self, "Expected block for sub.");
        return NULL;
    }

    BC_Token semi = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON, "Expected ';' after alias declaration.");

    const BC_Span final_span = BC_Span_Union(t_start, body->span);
    return BC_Node_NewSubDecl(final_span, t_name.lexeme, body);
}

BC_Node* BC_Parser_ParseAliasDecl(BC_Parser* t_self, BC_Token t_name, BC_Span t_span)
{
    if (t_self == NULL) return NULL;

    BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_AND, "Expected '&' for alias target.");

    BC_Token target_name = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_IDENTIFIER, "Expected identifier for alias target.");

    BC_Token semi = BC_Parser_Consume(t_self, BC_TOKEN_TYPE_PUNCT_SEMI_COLON, "Expected ';' after alias declaration.");

    const BC_Span total_span = BC_Span_Union(t_span, semi.span);

    return BC_Node_NewAliasDecl(total_span, t_name.lexeme, target_name.lexeme);
}