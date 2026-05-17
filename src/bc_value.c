#include "bc_value.h"

#include <stdlib.h>
#include <string.h>

BC_Value BC_Value_New(BC_ValueType t_type)
{
    BC_Value ret;
    ret.type = t_type;
    return ret;
}

void BC_Value_Free(BC_Value* t_self)
{
    if (t_self == NULL) return;

    switch (t_self->type) 
    {
        case BC_VALUE_TYPE_ALIAS:
        {
            if (t_self->as.alias) free((void*)t_self->as.alias);
            break;
        }

        case BC_VALUE_TYPE_TAPE:
        {
            BC_Tape_Free(t_self->as.tape);
            break;
        }

        case BC_VALUE_TYPE_SUB:
        {
            BC_Node_Free(t_self->as.sub);
            break;
        }

        case BC_VALUE_TYPE_BUILTIN:
        {
            t_self->as.builtin = NULL;
            break;
        }

        default:
        {
            break;
        }
    }

    memset(&t_self->as, 0, sizeof(t_self->as));
    t_self->type = BC_VALUE_TYPE_NULL;
}

size_t BC_Value_GetSize(BC_Value* t_self)
{
    if (t_self == NULL) return 0;

    if (t_self->type == BC_VALUE_TYPE_TAPE)
        return BC_Tape_GetSize(t_self->as.tape);
    
    if (t_self->type == BC_VALUE_TYPE_INTEGER)
        return 1;

    return 0;
}


void BC_Value_SetAt(BC_Value* t_self, size_t t_at, uint32_t t_value)
{
    if (t_self == NULL) return;

    if (t_self->type == BC_VALUE_TYPE_TAPE)
        BC_Tape_SetAt(t_self->as.tape, t_at, t_value);

    if (t_self->type == BC_VALUE_TYPE_INTEGER)
        t_self->as.integer = t_value; 
}

uint32_t BC_Value_GetAt(BC_Value* t_self, size_t t_at)
{
    if (t_self == NULL) return 0;

    if (t_self->type == BC_VALUE_TYPE_TAPE)
        return BC_Tape_GetAt(t_self->as.tape, t_at);
    
    if (t_self->type == BC_VALUE_TYPE_INTEGER && t_at == 0)
        return t_self->as.integer;

    return 0;
}

//

BC_Value BC_Value_NewInteger(uint32_t t_int)
{
    BC_Value ret = BC_Value_New(BC_VALUE_TYPE_INTEGER);
    ret.as.integer = t_int;
    return ret;
}

BC_Value BC_Value_NewAlias(const char* t_alias)
{
    BC_Value ret = BC_Value_New(BC_VALUE_TYPE_ALIAS);
    ret.as.alias = strdup(t_alias);
    return ret;
}

BC_Value BC_Value_NewTape(uint32_t t_tape_count)
{
    BC_Value ret = BC_Value_New(BC_VALUE_TYPE_TAPE);
    ret.as.tape = BC_Tape_New(t_tape_count);
    return ret;
}

BC_Value BC_Value_NewSub(BC_Node* t_sub)
{
    BC_Value ret = BC_Value_New(BC_VALUE_TYPE_SUB);
    ret.as.sub = t_sub;
    return ret;
}

BC_Value BC_Value_NewNull()
{
    return BC_Value_New(BC_VALUE_TYPE_NULL);
}

BC_Value BC_Value_NewBuiltin(BC_BuiltinFunc t_func)
{
    BC_Value ret = BC_Value_New(BC_VALUE_TYPE_BUILTIN);
    ret.as.builtin = t_func;
    return ret;
}

//

bool BC_Value_IsTape(const BC_Value* t_self)
{
    if (t_self == NULL) return false;
    return t_self->type == BC_VALUE_TYPE_TAPE || t_self->type == BC_VALUE_TYPE_INTEGER;
}

bool BC_Value_IsSub(const BC_Value* t_self)
{
    if (t_self == NULL) return false;
    return t_self->type == BC_VALUE_TYPE_SUB|| t_self->type == BC_VALUE_TYPE_BUILTIN;
}

bool BC_Value_IsAlias(const BC_Value* t_self)
{
    if (t_self == NULL) return false;
    return t_self->type == BC_VALUE_TYPE_ALIAS;
}

bool BC_Value_IsBuiltin(const BC_Value* t_self)
{
    if (t_self == NULL) return false;
    return t_self->type == BC_VALUE_TYPE_BUILTIN;
}

// 

void BC_Value_HeadInc(BC_Value* t_self, uint32_t t_amount)
{
    if (t_self == NULL) return;

    if (t_self->type == BC_VALUE_TYPE_TAPE)
        BC_Tape_HeadInc(t_self->as.tape, t_amount);
}

void BC_Value_HeadDec(BC_Value* t_self, uint32_t t_amount)
{
    if (t_self == NULL) return;
    
    if (t_self->type == BC_VALUE_TYPE_TAPE)
        BC_Tape_HeadDec(t_self->as.tape, t_amount);
}

void BC_Value_SlotInc(BC_Value* t_self, uint32_t t_amount)
{
    if (t_self == NULL) return;

    if (t_self->type == BC_VALUE_TYPE_TAPE)
        BC_Tape_SlotInc(t_self->as.tape, (int32_t)t_amount);
    
    if (t_self->type == BC_VALUE_TYPE_INTEGER)
        t_self->as.integer += t_amount;
}

void BC_Value_SlotDec(BC_Value* t_self, uint32_t t_amount)
{
    if (t_self == NULL) return;

    if (t_self->type == BC_VALUE_TYPE_TAPE)
        BC_Tape_SlotDec(t_self->as.tape, t_amount);

    if (t_self->type == BC_VALUE_TYPE_INTEGER)
        t_self->as.integer -= t_amount;
}

//

void BC_Value_HeadSet(BC_Value* t_self, uint32_t t_value) 
{
    if (t_self == NULL) return;

    if (t_self->type == BC_VALUE_TYPE_TAPE)
        BC_Tape_HeadSet(t_self->as.tape, t_value);
}

uint32_t BC_Value_HeadGet(const BC_Value* t_self)
{
    if (t_self == NULL) return 0;

    if (t_self->type == BC_VALUE_TYPE_TAPE)
        return BC_Tape_HeadGet(t_self->as.tape);

    return 0;
}

void BC_Value_SlotSet(BC_Value* t_self, uint32_t t_value)
{
    if (t_self == NULL) return;

    if (t_self->type == BC_VALUE_TYPE_TAPE)
        BC_Tape_SlotSet(t_self->as.tape, t_value);

    if (t_self->type == BC_VALUE_TYPE_INTEGER)
        t_self->as.integer = t_value;
}

uint32_t BC_Value_SlotGet(const BC_Value* t_self)
{
    if (t_self == NULL) return 0;
    
    if (t_self->type == BC_VALUE_TYPE_TAPE)
        return BC_Tape_SlotGet(t_self->as.tape);

    if (t_self->type == BC_VALUE_TYPE_INTEGER)
        return t_self->as.integer;

    return 0;
}

bool BC_Value_SizeSet(BC_Value* t_self, size_t t_size)
{
    if (t_self == NULL) return false;

    if (t_self->type == BC_VALUE_TYPE_TAPE)
        return BC_Tape_SetSize(t_self->as.tape, t_size);
}

size_t BC_Value_SizeGet(const BC_Value* t_self)
{
    if (t_self == NULL) return 0;

    if (t_self->type ==BC_VALUE_TYPE_TAPE)
        return BC_Tape_GetSize(t_self->as.tape);
        
    if (t_self->type == BC_VALUE_TYPE_INTEGER)
        return 1;

    return 0;
}