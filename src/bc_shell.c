#include "bc_shell.h"

#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

#include "bc_visitor.h"
#include "bc_parser.h"
#include "bc_lexer.h"
#include "bc_node.h"

int32_t BC_Shell_Run(BC_State* t_state)
{
    if (t_state == NULL) return EXIT_FAILURE;

    char input_buffer[8192] = {0};
    char line[1024];
    int depth = 0;
    bool in_string = false;
    bool is_buffering = false;
    
    while (true)
    {
        printf(is_buffering ? "... " : ">>> ");
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin)) break;

        if (strncmp(line, "exit", 4) == 0) return EXIT_SUCCESS;
        
        if (strncmp(line, "dump", 4) == 0)
        {
            BC_Shell_DumpState(t_state);
            input_buffer[0] = '\0';
            continue;
        }

        for (int32_t index = 0; line[index]; index++)
        {
            if (line[index] == '"' && (index == 0 || line[index - 1] != '\\'))
                in_string = !in_string;

            if (!in_string)
            {
                if (line[index] == '[' || line[index] == '{') depth++;
                if (line[index] == ']' || line[index] == '}') depth--;
            }
        }

        if (strlen(input_buffer) + strlen(line) < sizeof(input_buffer))
            strcat(input_buffer, line);
        
        if (depth == 0)
        {
            if (BC_Shell_HasStatementEnd(line))
            {
                BC_Shell_Execute(t_state, input_buffer);
                input_buffer[0] = '\0';
                is_buffering = false;
            }
            else
            {
                is_buffering = true; 
            }
        }
        else if (depth > 0)
        {
            is_buffering = true;
        }
        else
        {
            printf("Error: Too many closing brackets.\n");
            input_buffer[0] = '\0';
            depth = 0;
            is_buffering = false;
        }
    }

    return EXIT_SUCCESS;
}

void BC_Shell_Execute(BC_State* t_state, const char* t_input)
{
    if (t_state == NULL || t_input == NULL) return;

    BC_Lexer* lex = BC_Lexer_New(t_input, "<stdint>");
    BC_Parser* parser = BC_Parser_New(lex);
    BC_Node* ast = BC_Parser_Parse(parser);

    if (!parser->has_error)
    {
        BC_Visitor_Visit(t_state, ast);
    }
    else
    {
        BC_PrintNode(ast, 0, 0);
    }

    BC_Node_Free(ast);
    BC_Parser_Free(parser);
    BC_Lexer_Free(lex);
}

void BC_Shell_DumpState(BC_State* t_state)
{
    if (t_state == NULL) return;

    printf("\n--- MEMORY DUMP START ---\n");
    printf("------------------------------------------------------------\n");

    size_t count = BC_State_SymbolCount(t_state);
    
    if (count == 0) printf("%*s%s", 25, "", "NO DATA\n");

    for (size_t i = 0; i < count; i++)
    {
        BC_Symbol* sym = BC_State_GetSymboleAt(t_state, i);
        BC_Value* val = &sym->value;

        if (BC_Value_IsTape(val))
        {
            printf(" [TAPE ] %-25s | size: %u, head: %d, slot: [%d]\n",
                sym->name,
                BC_Value_SizeGet(val),
                BC_Value_HeadGet(val),
                BC_Value_SlotGet(val)
            );
        }
        else if (BC_Value_IsSub(val))
        {
            printf(" [SUB  ] %-25s | builtin: %s\n", 
                sym->name, BC_Value_IsBuiltin(val) ? "true" : "false"
            );
        }
        else if (BC_Value_IsAlias(val))
        {
            printf(" [ALIAS] %-25s | target: '%s'\n", sym->name, val->as.alias); 
        }
    }

    printf("------------------------------------------------------------\n");
    printf("--- MEMORY DUMP END ---\n\n");
}

bool BC_Shell_HasStatementEnd(const char* t_line) 
{
    if (t_line == NULL) return true;

    bool in_string = false;

    for (int index = 0; t_line[index] != '\0'; index++) 
    {
        if (t_line[index] == '"')
        {
            if (index == 0 || t_line[index - 1] != '\\')
                in_string = !in_string;
        }

        if (!in_string && t_line[index] == ';') return true;
    }

    return false;
}