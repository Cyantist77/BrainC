#ifndef _BC_STATE_H
#define _BC_STATE_H

#include <stdint.h>
#include <stdbool.h>

#include "bc_value.h"

#define BC_RESOLVE_MAX_DEPTH 1000
#define BC_MAX_CALL_DEPTH 1000

typedef struct BC_Symbol {

    const char* name;
    BC_Value value;

} BC_Symbol;

typedef struct BC_State {

    BC_Symbol* symbols;
    uint32_t call_depth;
    size_t capacity;
    size_t count;

    char** included_files;
    uint32_t included_count;
    uint32_t included_capacity;

} BC_State;

BC_State* BC_State_New();
void BC_State_Free(BC_State* t_self);

size_t BC_State_SymbolCount(BC_State* t_self);
BC_Symbol* BC_State_GetSymboleAt(BC_State* t_self, size_t t_index);

void BC_State_Remove(BC_State* t_self, const char* t_name);

void BC_State_DefineAlias(BC_State* t_self, const char* t_name, const char* t_target);
void BC_State_DefineInteger(BC_State* t_self, const char* t_name, uint32_t t_integer);
void BC_State_DefineSub(BC_State* t_self, const char* t_name, BC_Node* t_sub);
void BC_State_DefineBuiltin(BC_State* t_self, const char* t_name, BC_BuiltinFunc t_func);
void BC_State_DefineTape(BC_State* t_self, const char* t_name, uint32_t t_tape_count, const char* t_string_data);

void BC_State_Set(BC_State* t_self, const char* t_name, BC_Value t_value);

BC_Value* BC_State_Resolve(BC_State* t_self, const char* t_name);
BC_Value* BC_State_Get(BC_State* t_self, const char* t_name);

uint32_t BC_State_GetCallDepth(const BC_State* t_self);

void BC_State_CallDepthInc(BC_State* t_self);
void BC_State_CallDepthDec(BC_State* t_self);

bool BC_State_ShouldInclude(BC_State* t_state, const char* t_path);

#endif