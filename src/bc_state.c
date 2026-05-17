#include "bc_state.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "bc_libs.h"

BC_State* BC_State_New()
{
    BC_State* ret = (BC_State*)malloc(sizeof(BC_State));
    if (ret == NULL) return NULL;

    ret->call_depth = 0;
    ret->count = 0;
    ret->capacity = 8;

    ret->included_count = 0;
    ret->included_capacity = 8;

    ret->symbols = (BC_Symbol*)calloc(ret->capacity, sizeof(BC_Symbol));
    
    if (ret->symbols == NULL)
    {
        free(ret);
        return NULL;
    }

    ret->included_files = (char**)calloc(ret->included_capacity, sizeof(char*));
    
    if (ret->included_files == NULL)
    {
        free(ret->symbols); 
        free(ret);
        return NULL;
    }

    return ret;
}

void BC_State_Free(BC_State* t_self)
{
    if (t_self == NULL) return;

    if (t_self->symbols != NULL) 
    {
        for (size_t index = 0; index < t_self->count; index++)
        {
            BC_Symbol* sym = &t_self->symbols[index];
            BC_Value_Free(&sym->value);

            if (sym->name != NULL)
            {
                free((void*)sym->name);
                sym->name = NULL;
            }
        }
        
        free(t_self->symbols);
    }

    for (uint32_t index = 0; index < t_self->included_count; index++)
        free(t_self->included_files[index]);

    free(t_self->included_files);
    t_self->included_files = NULL;
}

size_t BC_State_SymbolCount(BC_State* t_self)
{
    if (t_self == NULL || t_self->symbols == NULL) return 0;
    return t_self->count;
}

BC_Symbol* BC_State_GetSymboleAt(BC_State* t_self, size_t t_index)
{
    if (t_self == NULL || t_self->symbols == NULL || t_index >= t_self->count) return NULL;
    return &t_self->symbols[t_index];
}

void BC_State_Remove(BC_State* t_self, const char* t_name)
{
    if (t_self == NULL || t_name == NULL) return;
    BC_Value* val = BC_State_Get(t_self, t_name);
    if (val == NULL) return;
    BC_Value_Free(val);
}

void BC_State_DefineAlias(BC_State* t_self, const char* t_name, const char* t_target)
{
    BC_State_Set(t_self, t_name, BC_Value_NewAlias(t_target));
}

void BC_State_DefineInteger(BC_State* t_self, const char* t_name, uint32_t t_integer)
{
    BC_State_Set(t_self, t_name, BC_Value_NewInteger(t_integer));
}

void BC_State_DefineTape(BC_State* t_self, const char* t_name, uint32_t t_tape_count, const char* t_string_data)
{
    if (t_self == NULL) return;
    BC_State_Set(t_self, t_name, BC_Value_NewTape(t_tape_count));
    BC_Value* tape = BC_State_Get(t_self, t_name);
    if (tape == NULL || t_string_data == NULL) return;

    size_t final_size = BC_Tape_GetSize(tape->as.tape);
    if (final_size > strlen(t_string_data)) final_size = (size_t)strlen(t_string_data); 

    for (size_t index = 0; index < final_size; index++)
    {
        BC_Tape_SetAt(tape->as.tape, index, (uint32_t)t_string_data[index]);
    }
}

void BC_State_DefineSub(BC_State* t_self, const char* t_name, BC_Node* t_sub)
{
    BC_State_Set(t_self, t_name, BC_Value_NewSub(t_sub));
}

void BC_State_DefineBuiltin(BC_State* t_self, const char* t_name, BC_BuiltinFunc t_func)
{
    BC_State_Set(t_self, t_name, BC_Value_NewBuiltin(t_func));
}

void BC_State_Set(BC_State* t_self, const char* t_name, BC_Value t_value) 
{
    if (t_self == NULL || t_name == NULL) return;

    for (size_t index = 0; index < t_self->count; index++) 
    {
        if (strcmp(t_self->symbols[index].name, t_name) == 0) 
        {
            BC_Value_Free(&t_self->symbols[index].value);
            t_self->symbols[index].value = t_value;
            return;
        }
    }

    if (t_self->count >= t_self->capacity)
    {
        size_t new_cap = (t_self->capacity == 0) ? 8 : t_self->capacity * 2;
        BC_Symbol* new_ptr = realloc(t_self->symbols, sizeof(BC_Symbol) * new_cap);
        
        if (new_ptr == NULL) return; 
        
        t_self->symbols = new_ptr;
        t_self->capacity = new_cap;
    }

    char* name_copy = strdup(t_name);
    if (name_copy == NULL) return;

    t_self->symbols[t_self->count].name = name_copy;
    t_self->symbols[t_self->count].value = t_value;

    t_self->count++;
}

BC_Value* BC_State_Get(BC_State* t_self, const char* t_name)
{
    if (t_self == NULL) return NULL;

    for (size_t index = 0; index < t_self->count; index++)
    {
        BC_Symbol* sym = &t_self->symbols[index];

        if (strcmp(sym->name, t_name) == 0)
            return &sym->value;
    }
    
    return NULL;
}

BC_Value* BC_State_Resolve(BC_State* t_self, const char* t_name)
{
    if (t_self == NULL || t_name ==  NULL) return NULL;
    int32_t depth = 0;
    const char* current_name = t_name;

    while (depth < BC_RESOLVE_MAX_DEPTH)
    {
        BC_Value* value = BC_State_Get(t_self, current_name);
        
        if (value == NULL) return NULL;
        if (value->type != BC_VALUE_TYPE_ALIAS) return value;

        if (current_name == NULL) return NULL;
        current_name = value->as.alias;
        depth++;
    }

    return NULL;
}

uint32_t BC_State_GetCallDepth(const BC_State* t_self)
{
    if (t_self == NULL) return 0;
    return t_self->call_depth;
}

void BC_State_CallDepthInc(BC_State* t_self)
{
    if (t_self == NULL) return;
    t_self->call_depth++;
}

void BC_State_CallDepthDec(BC_State* t_self)
{
    if (t_self == NULL) return;
    t_self->call_depth--;
}

bool BC_State_ShouldInclude(BC_State* t_state, const char* t_path)
{
    if (t_state == NULL || t_path == NULL) return false;

    for (uint32_t index = 0; index < t_state->included_count; index++)
        if (strcmp(t_state->included_files[index], t_path) == 0)
            return false;

    if (t_state->included_count >= t_state->included_capacity)
    {
        uint32_t new_capacity = t_state->included_capacity == 0 ? 8 : t_state->included_capacity * 2;
        char** temp = realloc(t_state->included_files, sizeof(char*) * new_capacity);
        
        if (temp != NULL) {
            fprintf(stderr, "Runtime Error\n    Could not reallocate include list.\n");
            return false;
        }
        
        t_state->included_files = temp;
        t_state->included_capacity = new_capacity;
    }
    
    char* path_copy = strdup(t_path);
    if (!path_copy) return false;

    t_state->included_files[t_state->included_count++] = path_copy;
    
    return true;
}

void BC_State_LoadNativeLib(BC_State* t_state, const char* t_name) {
    if (t_state == NULL || t_name == NULL) return;
    if (!BC_State_ShouldInclude(t_state, t_name)) return;
    BC_Libs_LoadNative(t_state, t_name);
}