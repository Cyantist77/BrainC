#include "bc_visitor.h"

#include <stdio.h>

#include "bc_engine.h"
#include "bc_libs.h"

void BC_Visitor_Visit(BC_State* t_state, BC_Node* t_node)
{
    if (t_state == NULL || t_node == NULL) return;

    switch (t_node->type)
    {
        case BC_NODE_TYPE_PROGRAM:
        case BC_NODE_TYPE_BLOCK:
        {
            BC_Visitor_VisitBlock(t_state, t_node);
            break;
        }

        case BC_NODE_TYPE_INCLUDE:
        {
            BC_Visitor_VisitInclude(t_state, t_node);
            break;
        }

        case BC_NODE_TYPE_LOOP:
        {
            BC_Visitor_VisitLoop(t_state, t_node);
            break;
        }

        case BC_NODE_TYPE_CALL:
        {
            BC_Visitor_VisitCall(t_state, t_node);
            break;
        }
        
        case BC_NODE_TYPE_VAR_USE:
        {
            break;
        }

        // declarations
        case BC_NODE_TYPE_SUB_DECL:
        {
            BC_Visitor_VisitSubDecl(t_state, t_node);
            break;
        }

        case BC_NODE_TYPE_TAPE_DECL:
        {
            BC_Visitor_VisitTapeDecl(t_state, t_node);
            break;
        }

        case BC_NODE_TYPE_ALIAS_DECL:
        {
            BC_Visitor_VisitAliasDecl(t_state, t_node);
            break;
        }

        // datas
        case BC_NODE_TYPE_LITERAL:
        case BC_NODE_TYPE_IDENTIFIER:
        {
            break;
        }

        // operations
        case BC_NODE_TYPE_OPERATION:
        {
            BC_Visitor_VisitOperation(t_state, t_node);
            break;
        }

        default:
        {
            break;
        }
    }
}

BC_Value BC_Visitor_Eval(BC_State* t_state, BC_Node* t_node)
{
    if (t_node == NULL || t_state == NULL) return BC_NULL_VAL;

    BC_Value res = BC_NULL_VAL;

    switch (t_node->type)
    {
        case BC_NODE_TYPE_LITERAL:
        {
            res = BC_Value_NewInteger(t_node->as.literal.value);
            break;
        }

        case BC_NODE_TYPE_IDENTIFIER:
        case BC_NODE_TYPE_VAR_USE:
        {
            BC_Value* resolved = BC_State_Resolve(t_state, t_node->as.identifier.name);
            if (resolved != NULL) res = *resolved; 
            break;
        }
        
        default:
        {
            break;
        }
    }

    return res;
}

void BC_Visitor_VisitBlock(BC_State* t_state, BC_Node* t_node)
{
    if (t_node == NULL || t_state == NULL) return;

    for (uint32_t index = 0; index < t_node->as.block.stmts_count; index++)
    {
        BC_Visitor_Visit(t_state, t_node->as.block.stmts[index]);
    }
}

void BC_Visitor_VisitLoop(BC_State* t_state, BC_Node* t_node)
{
    if (t_node == NULL || t_state == NULL) return;

    while (true)
    {
        BC_Value* loop_slot = BC_State_Resolve(t_state, t_node->as.loop.target_tape);
        if (loop_slot == NULL || BC_Value_SlotGet(loop_slot) == 0) break;
        BC_Visitor_VisitBlock(t_state, t_node->as.loop.body);
    }
}

void BC_Visitor_VisitCall(BC_State* t_state, BC_Node* t_node)
{
    if (t_state == NULL || t_node == NULL || BC_State_GetCallDepth(t_state) >= BC_SUB_MAX_DEPTH) return;

    BC_Value* func = BC_State_Resolve(t_state, t_node->as.call.name);
    
    if (func == NULL)
    {
        printf("Runtime Error\n  File '%s', line %d, column %d\n    Unknown sub '%s'\n",
            t_node->span.source_name, t_node->span.start.line,
            t_node->span.start.column, t_node->as.call.name
        );

        return;
    }

    if (func->type == BC_VALUE_TYPE_SUB)
    {
        BC_State_CallDepthInc(t_state);
        BC_Visitor_VisitBlock(t_state, func->as.sub);
        BC_State_CallDepthDec(t_state);
    }
    else if (func->type == BC_VALUE_TYPE_BUILTIN)
    {
        if(func->as.builtin) func->as.builtin(t_state);
    }
}

void BC_Visitor_VisitInclude(BC_State* t_state, BC_Node* t_node)
{
    if (t_node == NULL || t_state == NULL) return;

    const char* lib_path = t_node->as.include.lib_path;

    if (lib_path)
    {
        if (t_node->as.include.is_script_lib)
        {
            if (BC_State_ShouldInclude(t_state, lib_path))
            {
                FILE* file = fopen(lib_path, "r");

                if (file != NULL)
                {
                    fclose(file);
                    BC_Engine_RunFile(t_state, lib_path);
                }
                else
                {
                    printf("Runtime Error\n  File '%s', line %d, column %d\n    File '%s' not found.\n",
                        t_node->span.source_name, t_node->span.start.line,
                        t_node->span.start.column, lib_path
                    );
                }
            }
        }
        else
        {
            if (BC_State_ShouldInclude(t_state, lib_path))
            {
                const bool has_loaded = BC_Libs_LoadNative(t_state, lib_path);

                if (!has_loaded)
                {
                    printf("Runtime Error\n  File '%s', line %d, column %d\n    No lib '%s' available\n",
                        t_node->span.source_name, t_node->span.start.line,
                        t_node->span.start.column, lib_path
                    );
                }
            }
        }
    }
}

void BC_Visitor_VisitSubDecl(BC_State* t_state, BC_Node* t_node)
{
    if (t_node == NULL || t_state == NULL) return;
    BC_Node* body = BC_Node_Clone(t_node->as.sub_decl.body);
    BC_State_DefineSub(t_state, t_node->as.sub_decl.name, body);
}

void BC_Visitor_VisitTapeDecl(BC_State* t_state, BC_Node* t_node)
{
    if (t_node == NULL || t_state == NULL) return;
    const size_t max_tape_count = t_node->as.tape_decl.counts;
    BC_State_DefineTape(t_state, t_node->as.tape_decl.name, max_tape_count, t_node->as.tape_decl.string_data);
}

void BC_Visitor_VisitAliasDecl(BC_State* t_state, BC_Node* t_node)
{
    if (t_node == NULL || t_state == NULL) return;
    BC_State_DefineAlias(t_state, t_node->as.alias_decl.alias, t_node->as.alias_decl.target);
}

void BC_Visitor_VisitOperation(BC_State* t_state, BC_Node* t_node)
{
    if (t_node == NULL || t_state == NULL) return;

    BC_Value left  = BC_Visitor_Eval(t_state, t_node->as.operation.left);
    BC_Value right = BC_Visitor_Eval(t_state, t_node->as.operation.right);

    if (left.type == BC_VALUE_TYPE_NULL || right.type == BC_VALUE_TYPE_NULL)
    {
        return;
    }

    const uint32_t slot_left  = BC_Value_SlotGet(&left);
    const uint32_t slot_right = BC_Value_SlotGet(&right);
    const uint32_t head_left  = BC_Value_HeadGet(&left);
    const uint32_t size_right = BC_Value_GetSize(&right);

    if (left.type != BC_VALUE_TYPE_INTEGER && left.type != BC_VALUE_TYPE_TAPE)
    {
        return;
    }

    switch (t_node->as.operation.op_type)
    {
        case BC_OPERATION_TYPE_UNDEFIED:
        {
            break;
        }

        case BC_OPERATION_TYPE_SLOT_INC:
        {
            BC_Value_SlotInc(&right, slot_left);
            break;
        }

        case BC_OPERATION_TYPE_SLOT_DEC:
        {
            BC_Value_SlotDec(&right, slot_left);
            break;
        }

        case BC_OPERATION_TYPE_SLOT_SET:
        {
            BC_Value_SlotSet(&right, slot_left);
            break;
        }

        case BC_OPERATION_TYPE_SLOT_GET:
        {
            BC_Value_SlotSet(&left, slot_right);
            break;
        }
        
        case BC_OPERATION_TYPE_HEAD_INC:
        {
            BC_Value_HeadInc(&right, slot_left);
            break;
        }

        case BC_OPERATION_TYPE_HEAD_DEC:
        {
            BC_Value_HeadDec(&right, slot_left);
            break;
        }

        case BC_OPERATION_TYPE_HEAD_SET:
        {
            BC_Value_HeadSet(&right, slot_left);
            break;
        }

        case BC_OPERATION_TYPE_SIZE_GET:
        {
            BC_Value_SlotSet(&left, size_right);
            break;
        }

        case BC_OPERATION_TYPE_SIZE_SET:
        {
            const bool has_resized = BC_Value_SizeSet(&right, slot_left);

            if (!has_resized)
            {
                printf("Runtime Error\n  File '%s', line %d, column %d\n    Tape resize failed (out of memory)\n",
                    t_node->span.source_name, t_node->span.start.line, t_node->span.start.column
                );
            }

            break;
        }
    }
}