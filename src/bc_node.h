#ifndef _BC_NODE_H
#define _BC_NODE_H

#include <stdbool.h>
#include <stdint.h>

#include "bc_token.h"
#include "bc_span.h"

#define BC_NULL_NODE ((BC_Node){0})

typedef enum BC_NodeType {

    BC_NODE_TYPE_UNKNOWN = 0,
    BC_NODE_TYPE_PROGRAM,

    // control structures
    BC_NODE_TYPE_BLOCK,
    BC_NODE_TYPE_LOOP,
    BC_NODE_TYPE_CALL,
    BC_NODE_TYPE_VAR_USE,

    BC_NODE_TYPE_INCLUDE,

    // declarations
    BC_NODE_TYPE_SUB_DECL,
    BC_NODE_TYPE_TAPE_DECL,
    BC_NODE_TYPE_ALIAS_DECL,

    // datas
    BC_NODE_TYPE_LITERAL,
    BC_NODE_TYPE_IDENTIFIER,

    // operations
    BC_NODE_TYPE_OPERATION,

    BC_NODE_TYPE_NOOP,

    BC_NODE_TYPE_COUNT,

} BC_NodeType;

typedef enum BC_OperationType {

    BC_OPERATION_TYPE_UNDEFIED,

    BC_OPERATION_TYPE_SLOT_INC,
    BC_OPERATION_TYPE_SLOT_DEC,
    BC_OPERATION_TYPE_SLOT_SET,
    BC_OPERATION_TYPE_SLOT_GET,
    
    BC_OPERATION_TYPE_HEAD_INC,
    BC_OPERATION_TYPE_HEAD_DEC,
    BC_OPERATION_TYPE_HEAD_SET,
    BC_OPERATION_TYPE_HEAD_GET,

    BC_OPERATION_TYPE_SIZE_SET,
    BC_OPERATION_TYPE_SIZE_GET,

} BC_OperationType;

typedef struct BC_Node {

    BC_NodeType type;
    BC_Span span;

    union {
        
        //control

        struct {

            uint32_t stmts_count;
            struct BC_Node** stmts;

        } block;

        struct {

            const char* target_tape;
            struct BC_Node* body;    

        } loop;

        struct {

           const char* name;

        } call;

        struct {

            bool is_script_lib;
            const char* lib_path;

        } include;

        // declaration

        struct {

            const char* name;
            struct BC_Node* body;

        } sub_decl;

        struct {

            const char* string_data;
            const char* name;
            uint32_t counts;

        } tape_decl;

        struct {
            
            const char* alias;
            const char* target;

        } alias_decl;

        // datas

        struct {

            int32_t value;

        } literal;

        struct {

            const char* name;

        } identifier;

        struct {

            const char* name;

        } var_use;

        // operations

        struct {

            BC_OperationType op_type;
            struct BC_Node* left;
            struct BC_Node* right;
        
        } operation;

    } as;
    
} BC_Node;

BC_Node* BC_Node_New(BC_Span t_span, BC_NodeType t_type);
void BC_Node_Free(BC_Node* t_self);

BC_Node* BC_Node_Clone(BC_Node* t_original);

BC_Node* BC_Node_NewUnknown(BC_Span t_span);
BC_Node* BC_Node_NewProgram(BC_Span t_span, uint32_t t_stmts_count, BC_Node** t_stmts);

BC_Node* BC_Node_NewLoop(BC_Span t_span, const char* t_target_tape, BC_Node* t_body);
BC_Node* BC_Node_NewBlock(BC_Span t_span, uint32_t t_stmts_count, BC_Node** t_stmts);
BC_Node* BC_Node_NewSubCall(BC_Span t_span, const char* t_name);

BC_Node* BC_Node_NewInclude(BC_Span t_span, const char* t_path, bool t_is_script_lib);

BC_Node* BC_Node_NewLiteral(BC_Span t_span, int32_t t_value);
BC_Node* BC_Node_NewIdentifier(BC_Span t_span, const char* t_identifier);
BC_Node* BC_Node_NewVarUse(BC_Span t_span, const char* t_name);

BC_Node* BC_Node_NewSubDecl(BC_Span t_span, const char* t_name, BC_Node* t_body);
BC_Node* BC_Node_NewAliasDecl(BC_Span t_span, const char* t_name, const char* t_target);
BC_Node* BC_Node_NewTapeDecl(BC_Span t_span, const char* t_name, uint32_t t_count, const char* t_string_data);

BC_Node* BC_Node_NewAssign(BC_Span t_span, const char* t_target_id, BC_Node* t_source_expr);
BC_Node* BC_Node_NewOperation(BC_Span t_span, BC_OperationType t_type, BC_Node* t_left, BC_Node* t_right);

BC_Node* BC_Node_NewNoOp(BC_Span t_span);

void BC_PrintNode(BC_Node* t_node, uint32_t t_depth, uint64_t t_mask);
static uint64_t BC_UpdateMask(uint64_t t_mask, uint32_t t_depth, bool t_add_bar);
static void BC_PrintIdent(uint32_t t_dept, uint64_t t_mask);
static char* BC_BinaryOpTypeToText(BC_OperationType t_type);

#endif