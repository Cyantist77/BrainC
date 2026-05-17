#ifndef _BC_VAL_H
#define _BC_VAL_H

#include <stdint.h>

#include "bc_tape.h"
#include "bc_node.h"

#define BC_NULL_VAL ((BC_Value){0})

typedef struct BC_State BC_State;

typedef void (*BC_BuiltinFunc)(struct BC_State* t_state);

typedef enum BC_ValueType {

    BC_VALUE_TYPE_INTEGER,
    BC_VALUE_TYPE_BUILTIN,
    BC_VALUE_TYPE_ALIAS,
    BC_VALUE_TYPE_TAPE,
    BC_VALUE_TYPE_NULL,
    BC_VALUE_TYPE_SUB,
    
} BC_ValueType;

typedef struct BC_Value {

    BC_ValueType type;

    union {
        
        BC_Node* sub;
        BC_Tape* tape;
        uint32_t integer;
        const char* alias;
        BC_BuiltinFunc builtin;

    } as;

} BC_Value;

BC_Value BC_Value_New(BC_ValueType t_type);
void BC_Value_Free(BC_Value* t_self);

BC_Value BC_Value_NewSub(BC_Node* t_sub);
BC_Value BC_Value_NewInteger(uint32_t t_int);
BC_Value BC_Value_NewAlias(const char* t_alias);
BC_Value BC_Value_NewTape(uint32_t t_tape_counts);
BC_Value BC_Value_NewBuiltin(BC_BuiltinFunc t_func);
BC_Value BC_Value_NewNull();

bool BC_Value_IsTape(const BC_Value* t_self);
bool BC_Value_IsSub(const BC_Value* t_self);
bool BC_Value_IsAlias(const BC_Value* t_self);
bool BC_Value_IsBuiltin(const BC_Value* t_self);


size_t BC_Value_GetSize(BC_Value* t_self);

void BC_Value_SetAt(BC_Value* t_self, size_t t_at, uint32_t t_value);
uint32_t BC_Value_GetAt(BC_Value* t_self, size_t t_at);

void BC_Value_HeadInc(BC_Value* t_self, uint32_t t_amount);
void BC_Value_HeadDec(BC_Value* t_self, uint32_t t_amount);

void BC_Value_SlotInc(BC_Value* t_self, uint32_t t_amount);
void BC_Value_SlotDec(BC_Value* t_self, uint32_t t_amount);

void BC_Value_HeadSet(BC_Value* t_self, uint32_t t_value);
uint32_t BC_Value_HeadGet(const BC_Value* t_self);

void BC_Value_SlotSet(BC_Value* t_self, uint32_t t_value);
uint32_t BC_Value_SlotGet(const BC_Value* t_self);

bool BC_Value_SizeSet(BC_Value* t_self, size_t t_size);
size_t BC_Value_SizeGet(const BC_Value* t_self);


#endif