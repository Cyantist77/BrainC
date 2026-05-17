#include "bc_node.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

BC_Node* BC_Node_New(BC_Span t_span, BC_NodeType t_type)
{
    BC_Node* ret = (BC_Node*)malloc(sizeof(BC_Node));
    if (ret == NULL) return NULL;
    ret->type = t_type;
    ret->span = t_span;
    return ret;
}

void BC_Node_Free(BC_Node* t_self)
{
    if (t_self == NULL) return;

    switch (t_self->type)
    {
        // control statments

        case BC_NODE_TYPE_PROGRAM:
        case BC_NODE_TYPE_BLOCK:
        {
            if (t_self->as.block.stmts)
            {
                for (uint32_t index = 0; index < t_self->as.block.stmts_count; index++)
                    BC_Node_Free(t_self->as.block.stmts[index]);

                free(t_self->as.block.stmts);
            }

            t_self->as.block.stmts = NULL;
            t_self->as.block.stmts_count = 0;
            break;
        }

        case BC_NODE_TYPE_LOOP:
        {
            if (t_self->as.loop.target_tape)  free((void*)t_self->as.loop.target_tape);
            t_self->as.loop.target_tape =  NULL;
            BC_Node_Free(t_self->as.loop.body);
            break;
        }

        case BC_NODE_TYPE_CALL:
        {
            if (t_self->as.call.name) free((void*)t_self->as.call.name);
            t_self->as.call.name = NULL;
            break;
        }
        
        case BC_NODE_TYPE_INCLUDE:
        {
            if (t_self->as.include.lib_path) free((void*)t_self->as.include.lib_path);
            t_self->as.include.lib_path = NULL;
            t_self->as.include.is_script_lib = false;
            break;
        }

        // declarations

        case BC_NODE_TYPE_SUB_DECL:
        {
            if (t_self->as.sub_decl.name) free((void*)t_self->as.sub_decl.name);            
            
            BC_Node_Free(t_self->as.sub_decl.body);

            t_self->as.sub_decl.name = NULL;
            t_self->as.sub_decl.body = NULL;

            break;
        }

        case BC_NODE_TYPE_TAPE_DECL:
        {
            if (t_self->as.tape_decl.name) free((void*)t_self->as.tape_decl.name);
            if (t_self->as.tape_decl.string_data) free((void*)t_self->as.tape_decl.string_data);
            
            t_self->as.tape_decl.string_data = NULL;
            t_self->as.tape_decl.name = NULL;
            t_self->as.tape_decl.counts = 0;

            break;
        }

        case BC_NODE_TYPE_ALIAS_DECL:
        {
            if (t_self->as.alias_decl.alias) free((void*)t_self->as.alias_decl.alias);
            if (t_self->as.alias_decl.target) free((void*)t_self->as.alias_decl.target);
            t_self->as.alias_decl.alias = NULL;
            t_self->as.alias_decl.target = NULL;
            break;
        }

        // datas

        case BC_NODE_TYPE_LITERAL:
        {
            t_self->as.literal.value = 0;
            break;
        }

        case BC_NODE_TYPE_IDENTIFIER:
        {
            if (t_self->as.identifier.name) free((void*)t_self->as.identifier.name);

            t_self->as.identifier.name = NULL;
            break;
        }

        case BC_NODE_TYPE_VAR_USE:
        {
            if (t_self->as.var_use.name) free((void*)t_self->as.var_use.name);
            t_self->as.var_use.name = NULL;
            break;
        }

        // operations

        case BC_NODE_TYPE_OPERATION:
        {
            BC_Node_Free(t_self->as.operation.left);
            BC_Node_Free(t_self->as.operation.right);
            t_self->as.operation.op_type = BC_OPERATION_TYPE_UNDEFIED;
            t_self->as.operation.left = NULL;
            t_self->as.operation.right = NULL;
            break;
        }

        case BC_NODE_TYPE_NOOP:
            break;

        default: break;
    }
}

BC_Node* BC_Node_Clone(BC_Node* t_original)
{
    if (t_original == NULL) return NULL;

    BC_Node* copy = BC_Node_New(t_original->span, t_original->type);

    switch (t_original->type)
    {
        case BC_NODE_TYPE_PROGRAM:
        case BC_NODE_TYPE_BLOCK:
        {
            const uint32_t counts = t_original->as.block.stmts_count;
            struct BC_Node** stmts = malloc(sizeof(BC_Node*) * counts);
            copy->as.block.stmts_count = counts;
            copy->as.block.stmts = stmts;

            for (uint32_t index = 0; index < copy->as.block.stmts_count; index++)
            {
                copy->as.block.stmts[index] = BC_Node_Clone(t_original->as.block.stmts[index]);
            }
            break;
        }
    
        case BC_NODE_TYPE_INCLUDE:
        {
            if (t_original->as.include.lib_path)
                copy->as.include.lib_path = strdup(t_original->as.include.lib_path);
            
            copy->as.include.is_script_lib = t_original->as.include.is_script_lib;
                
            break;
        }

        // control structures
        case BC_NODE_TYPE_LOOP:
        {
            if (t_original->as.loop.target_tape)
                copy->as.loop.target_tape = strdup(t_original->as.loop.target_tape);

            copy->as.loop.body = BC_Node_Clone(t_original->as.loop.body);

            break;
        }
        
        case BC_NODE_TYPE_CALL:
        {
            if (t_original->as.call.name)
                copy->as.call.name = strdup(t_original->as.call.name);
            
            break;
        }
        
        case BC_NODE_TYPE_VAR_USE:
        {
            if (t_original->as.var_use.name)
                copy->as.var_use.name = strdup(t_original->as.var_use.name);

            break;
        }
        

        // declarations
        case BC_NODE_TYPE_SUB_DECL:
        {
            if (t_original->as.sub_decl.name)
                copy->as.sub_decl.name = strdup(t_original->as.sub_decl.name);
            
            copy->as.sub_decl.body = BC_Node_Clone(t_original->as.sub_decl.body);
            
            break;
        }
        
        case BC_NODE_TYPE_TAPE_DECL:
        {
            if (t_original->as.tape_decl.string_data)
                copy->as.tape_decl.string_data = strdup(t_original->as.tape_decl.string_data);
            
            if (t_original->as.tape_decl.name)
                copy->as.tape_decl.name = strdup(t_original->as.tape_decl.name);
            
            copy->as.tape_decl.counts = t_original->as.tape_decl.counts;
            break;
        }
        
        case BC_NODE_TYPE_ALIAS_DECL:
        {
            if (t_original->as.alias_decl.alias)
                copy->as.alias_decl.alias = strdup(t_original->as.alias_decl.alias);
            
            if (t_original->as.alias_decl.target)
                copy->as.alias_decl.target = strdup(t_original->as.alias_decl.target);
            
            break;
        }
        

        // datas
        case BC_NODE_TYPE_LITERAL:
        {
            copy->as.literal.value = t_original->as.literal.value;
            break;
        }
        
        case BC_NODE_TYPE_IDENTIFIER:
        {
            if (t_original->as.identifier.name)
                copy->as.identifier.name = strdup(t_original->as.identifier.name);
            
            break;
        }
        
        // operations
        case BC_NODE_TYPE_OPERATION:
        {
            copy->as.operation.op_type = t_original->as.operation.op_type;
            copy->as.operation.left = BC_Node_Clone(t_original->as.operation.left);
            copy->as.operation.right = BC_Node_Clone(t_original->as.operation.right);
            break;
        }
        
        default:
        {
            copy->as = t_original->as; 
            break;
        }
    }
    
    return copy;
}

BC_Node* BC_Node_NewUnknown(BC_Span t_span)
{
    return BC_Node_New(t_span, BC_NODE_TYPE_UNKNOWN);
}

BC_Node* BC_Node_NewProgram(BC_Span t_span, uint32_t t_stmts_count, BC_Node** t_stmts)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_PROGRAM);
    if (ret == NULL) return NULL;

    ret->as.block.stmts = t_stmts;
    ret->as.block.stmts_count = t_stmts_count;

    return ret;
}

BC_Node* BC_Node_NewLoop(BC_Span t_span, const char* t_target_tape, BC_Node* t_body)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_LOOP);
    if (ret == NULL) return NULL;
    ret->as.loop.body = t_body;
    ret->as.loop.target_tape = strdup(t_target_tape);
    return ret;
}

BC_Node* BC_Node_NewBlock(BC_Span t_span, uint32_t t_stmts_count, BC_Node** t_stmts)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_BLOCK);
    if (ret == NULL) return NULL;
    ret->as.block.stmts = t_stmts,
    ret->as.block.stmts_count = t_stmts_count;
    return ret;
}

BC_Node* BC_Node_NewSubCall(BC_Span t_span, const char* t_name)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_CALL);
    if (ret == NULL) return NULL;
    ret->as.call.name = strdup(t_name);
    return ret;
}

BC_Node* BC_Node_NewInclude(BC_Span t_span, const char* t_path, bool t_is_script_lib)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_INCLUDE);
    if (ret == NULL) return NULL;
    ret->as.include.lib_path = strdup(t_path);
    ret->as.include.is_script_lib = t_is_script_lib;
    return ret;
}

BC_Node* BC_Node_NewLiteral(BC_Span t_span, int32_t t_value)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_LITERAL);
    if (ret == NULL) return NULL;
    ret->as.literal.value = t_value;
    return ret;
}

BC_Node* BC_Node_NewIdentifier(BC_Span t_span, const char* t_identifier)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_IDENTIFIER);
    if (ret == NULL) return NULL;
    ret->as.identifier.name = strdup(t_identifier);
    return ret;
}

BC_Node* BC_Node_NewVarUse(BC_Span t_span, const char* t_name)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_VAR_USE);
    if (ret == NULL) return NULL;
    ret->as.var_use.name = strdup(t_name);
    return ret;
}

BC_Node* BC_Node_NewSubDecl(BC_Span t_span, const char* t_name, BC_Node* t_body)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_SUB_DECL);
    if (ret == NULL) return NULL;
    ret->as.sub_decl.name = strdup(t_name);
    ret->as.sub_decl.body = t_body;
    return ret;
}

BC_Node* BC_Node_NewTapeDecl(BC_Span t_span, const char* t_name, uint32_t t_count, const char* t_string_data)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_TAPE_DECL);
    if (ret == NULL) return NULL;

    ret->as.tape_decl.name = strdup(t_name);
    ret->as.tape_decl.counts = t_count;
    ret->as.tape_decl.string_data = strdup(t_string_data);
    
    return ret;
}

BC_Node* BC_Node_NewAliasDecl(BC_Span t_span, const char* t_alias, const char* t_target)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_ALIAS_DECL);
    if (ret == NULL) return NULL;
    ret->as.alias_decl.alias = strdup(t_alias);
    ret->as.alias_decl.target = strdup(t_target);
    return ret;
}

BC_Node* BC_Node_NewOperation(BC_Span t_span, BC_OperationType t_type, BC_Node* t_left, BC_Node* t_right)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_OPERATION);
    if (ret == NULL) return NULL;
    ret->as.operation.op_type = t_type;
    ret->as.operation.left = t_left;
    ret->as.operation.right = t_right;
    return ret;
}

BC_Node* BC_Node_NewNoOp(BC_Span t_span)
{
    BC_Node* ret = BC_Node_New(t_span, BC_NODE_TYPE_OPERATION);
}

// pretty priter

static uint64_t BC_UpdateMask(uint64_t t_mask, uint32_t t_depth, bool t_add_bar)
{
    if (t_add_bar) return t_mask | (1ULL << t_depth);
    else return t_mask & ~(1ULL << t_depth);
}

static void BC_PrintIdent(uint32_t t_depth, uint64_t t_mask)
{
    for (uint32_t index = 0; index < t_depth; index++)
        printf(((t_mask >> index) & 1) ?  "|" : " ");
}

static char* BC_IteredTypeToText(BC_OperationType t_type)
{
    switch (t_type)
    {
        case BC_OPERATION_TYPE_UNDEFIED: return "<undefined>";

        case BC_OPERATION_TYPE_SLOT_INC: return "<slot inc>";
        case BC_OPERATION_TYPE_SLOT_DEC: return "<slot dec>";
        case BC_OPERATION_TYPE_SLOT_SET: return "<slot set>";
        case BC_OPERATION_TYPE_SLOT_GET: return "<slot get>";
        
        case BC_OPERATION_TYPE_HEAD_INC: return "<head inc>";
        case BC_OPERATION_TYPE_HEAD_DEC: return "<head dec>";
        case BC_OPERATION_TYPE_HEAD_SET: return "<head set>";
        case BC_OPERATION_TYPE_HEAD_GET: return "<head get>";

        default: "<error type>";
    }

    return "<unreachable type>";
}

void BC_PrintNode(BC_Node* t_node, uint32_t t_depth, uint64_t t_mask)
{
    if (t_node == NULL) return;

    switch (t_node->type)
    {
        case BC_NODE_TYPE_UNKNOWN:
        {
            printf("[UnknowStmt]\n");
            break;
        }

        // control structure 

        case BC_NODE_TYPE_PROGRAM:
        case BC_NODE_TYPE_BLOCK:
        {
            if (t_node->type == BC_NODE_TYPE_BLOCK)
                printf("[Block]\n");
            else
                printf("[Program]\n");

            const uint32_t count = t_node->as.block.stmts_count;
            const uint64_t prog_mask = BC_UpdateMask(t_mask, t_depth, true);

            BC_PrintIdent(t_depth + 1, prog_mask);
            printf("_ stmts_count: %d\n", count);

            if (count > 0)
            {
                BC_PrintIdent(t_depth + 1, prog_mask);
                printf("___ stmts ___\n");
            
                for (uint32_t index = 0; index < count; index++)
                {
                    const bool is_last = index + 1 == count;
                    BC_PrintIdent(t_depth + 2, prog_mask);
                    printf("%s [%u]: ", is_last ?  "_" : "-", index);

                    const uint64_t child_mask = BC_UpdateMask(prog_mask, t_depth + 2, !is_last);
                    BC_PrintNode(t_node->as.block.stmts[index], t_depth + 3, child_mask);
                }
            }

            break;
        }

        case BC_NODE_TYPE_INCLUDE:
        {
            printf("[Include]\n");
            const uint64_t inc_mask = BC_UpdateMask(t_mask, t_depth, true);
            
            BC_PrintIdent(t_depth + 1, inc_mask);
            printf("- is_script_lib: '%s'\n", t_node->as.include.is_script_lib ? "true" : "false");
            
            BC_PrintIdent(t_depth + 1, inc_mask);
            printf("_ lib_path: '%s'\n", t_node->as.include.lib_path);
            
            break;
        }
        
        case BC_NODE_TYPE_LOOP:
        {
            printf("[Loop]\n");

            const uint64_t loop_mask = BC_UpdateMask(t_mask, t_depth, true);
            BC_PrintIdent(t_depth + 1, loop_mask);
            printf("- target_tape: '%s'\n", t_node->as.loop.target_tape);

            BC_PrintIdent(t_depth + 1, loop_mask);
            printf("_ body: ");
            BC_PrintNode(t_node->as.loop.body, t_depth + 2, t_mask);
            break;
        }

        case BC_NODE_TYPE_CALL:
        {
            printf("[Call]\n");

            const uint64_t call_mask = BC_UpdateMask(t_mask, t_depth, true);

            BC_PrintIdent(t_depth + 1, call_mask);
            printf("_ name: '%s'\n", t_node->as.call.name);

            break;
        }

        // declarations

        case BC_NODE_TYPE_SUB_DECL:
        {
            printf("[SubDecl]\n");

            const uint64_t sub_mask = BC_UpdateMask(t_mask, t_depth, true);

            BC_PrintIdent(t_depth + 1, sub_mask);
            printf("- name: '%s'\n", t_node->as.sub_decl.name);

            BC_PrintIdent(t_depth + 1, sub_mask);
            printf("_ body: ");
            BC_PrintNode(t_node->as.sub_decl.body, t_depth + 2, t_mask);

            break;
        }

        case BC_NODE_TYPE_TAPE_DECL:
        {
            printf("[TapeDecl]\n");

            const uint64_t tape_mask = BC_UpdateMask(t_mask, t_depth, true);

            BC_PrintIdent(t_depth + 1, tape_mask);
            printf("- name: '%s'\n", t_node->as.tape_decl.name);
            
            BC_PrintIdent(t_depth + 1, tape_mask);
            printf("- string_data: '%s'\n", t_node->as.tape_decl.string_data ? t_node->as.tape_decl.string_data : "NULL");

            BC_PrintIdent(t_depth + 1, tape_mask);
            printf("_ count: %d\n", t_node->as.tape_decl.counts);

            break;
        }

        case BC_NODE_TYPE_ALIAS_DECL:
        {
            printf("[AliasDecl]\n");

            const uint64_t als_mask = BC_UpdateMask(t_mask, t_depth, true);

            BC_PrintIdent(t_depth + 1, als_mask);
            printf("- alias: '%s'\n", t_node->as.alias_decl.alias);

            BC_PrintIdent(t_depth + 1, als_mask);
            printf("_ target: '%s'\n", t_node->as.alias_decl.target);

            break;
        }


        // datas
        case BC_NODE_TYPE_LITERAL:
        {
            printf("[Literal]\n");
            const uint64_t lit_mask = BC_UpdateMask(t_mask, t_depth, true);
            BC_PrintIdent(t_depth + 1, lit_mask);
            printf("_ value: %d\n", t_node->as.literal.value);
            break;
        }

        case BC_NODE_TYPE_IDENTIFIER:
        {
            printf("[Identifier]\n");
            const uint64_t id_mask = BC_UpdateMask(t_mask, t_depth, true);
            BC_PrintIdent(t_depth + 1, id_mask);
            printf("_ name: '%s'\n", t_node->as.identifier.name);
            break;
        }

        case BC_NODE_TYPE_VAR_USE:
        {
            printf("[VarUse]\n");
            const uint64_t var_mask = BC_UpdateMask(t_mask, t_depth, true);
            BC_PrintIdent(t_depth + 1, var_mask);
            printf("_ name: '%s'\n", t_node->as.var_use.name);
            break;
        }

        // operations
        case BC_NODE_TYPE_OPERATION:
        {
            printf("[Operation]\n");
            const uint64_t it_mask = BC_UpdateMask(t_mask, t_depth, true);
            BC_PrintIdent(t_depth + 1, it_mask);
            int32_t type_val = t_node->as.operation.op_type;
            printf("- op type name: '%s'\n", BC_IteredTypeToText(type_val));
            BC_PrintIdent(t_depth + 1, it_mask);
            printf("- op type value: %d\n", type_val);
            BC_PrintIdent(t_depth + 1, it_mask);
            printf("- left: ");
            BC_PrintNode(t_node->as.operation.left, t_depth + 2, it_mask);
            BC_PrintIdent(t_depth + 1, it_mask);
            printf("_ right: ");
            BC_PrintNode(t_node->as.operation.right, t_depth + 2, it_mask);
            break;
        }

        case BC_NODE_TYPE_NOOP:
        {
            printf("[Noop]\n");
            break;
        }

        default: break;
    }
}