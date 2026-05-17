#include "bc_engine.h"

#include <stdlib.h>
#include <stdio.h>

#include "bc_lexer.h"
#include "bc_parser.h"
#include "bc_node.h"
#include "bc_visitor.h"

int32_t BC_Engine_RunFile(BC_State* t_state, const char* t_file_path) 
{
    if (t_state == NULL || t_file_path == NULL) return EXIT_FAILURE;

    FILE* file = fopen(t_file_path, "rb");
    
    if (file == NULL)
    {
        fprintf(stderr, "Runtime Error: Could not open file '%s'\n", t_file_path);
        return EXIT_FAILURE;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (size < 0)
    {
        fclose(file);
        return EXIT_FAILURE;
    }

    char* buffer = (char*)malloc(size + 1);
    
    if (!buffer)
    {
        fprintf(stderr, "Error: Memory allocation failed for file '%s'\n", t_file_path);
        fclose(file);
        return EXIT_FAILURE;
    }

    size_t read_size = fread(buffer, 1, size, file);
    buffer[read_size] = '\0';
    fclose(file);

    const int32_t result = BC_Engine_RunString(t_state, buffer, t_file_path);

    free(buffer);

    return result;
}

int32_t BC_Engine_RunString(BC_State* t_state, const char* t_code, const char* t_file_name)
{
    BC_Lexer* lex = BC_Lexer_New(t_code, t_file_name);
    BC_Parser* parser = BC_Parser_New(lex);

    if (!parser->has_error)
    {
        BC_Node* ast = BC_Parser_Parse(parser);
        if (!parser->has_error) BC_Visitor_Visit(t_state, ast);
        BC_Node_Free(ast);
    }

    BC_Lexer_Free(lex);
    BC_Parser_Free(parser);
    return EXIT_SUCCESS;
}

int32_t BC_Engine_CallSub(BC_State* t_state, const char* t_sub_name) 
{
    if (!t_state || !t_sub_name) return -1;
    BC_Value* sub = BC_State_Resolve(t_state, t_sub_name);

    if (sub == NULL)
    {
        printf("Runtime Error: Subroutine '@%s' not found.\n", t_sub_name);
        return EXIT_FAILURE;
    }

    if (sub->type == BC_VALUE_TYPE_BUILTIN)
    {
        if (sub->as.builtin) sub->as.builtin(t_state);
        return EXIT_SUCCESS;
    }

    if (sub->as.sub)
    {
        BC_Visitor_Visit(t_state, sub->as.sub);
        return 0;
    }

    return EXIT_FAILURE;
}