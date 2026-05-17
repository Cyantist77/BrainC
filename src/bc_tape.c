#include "bc_tape.h"

#include <stdlib.h>
#include <string.h>

BC_Tape* BC_Tape_New(size_t t_size)
{
    BC_Tape* ret = (BC_Tape*)malloc(sizeof(BC_Tape));
    if (ret == NULL) return NULL;
    
    ret->slots = (uint32_t*)calloc(t_size, sizeof(uint32_t));
    
    if (ret->slots == NULL)
    {
        free(ret);
        return NULL;
    }

    ret->size = t_size;
    ret->head = 0;
    return ret;
}

void BC_Tape_Free(BC_Tape* t_self)
{
    if (t_self == NULL) return;

    if (t_self->slots) free(t_self->slots);

    t_self->slots = NULL;
    t_self->size = 0;
    t_self->head = 0;
}

bool BC_Tape_SetSize(BC_Tape* t_self, size_t t_new_size)
{
    if (t_self == NULL || t_new_size == 0 || t_self->size == t_new_size) return false;
    uint32_t* new_slots = realloc(t_self->slots, t_new_size * sizeof(uint32_t));
    
    if (new_slots == NULL) return false;

    t_self->slots = new_slots;

    if (t_new_size > t_self->size)
        for (size_t index = t_self->size; index < t_new_size; index++)
            t_self->slots[index] = 0;

    t_self->size = t_new_size;

    if (t_self->head >= t_new_size)
        t_self->head = t_new_size - 1;
    
    return true;
}

size_t BC_Tape_GetSize(const BC_Tape* t_self)
{
    if (t_self == NULL) return 0;
    return t_self->size;
}

void BC_Tape_SetAt(const BC_Tape* t_self, uint32_t t_slot, uint32_t t_value)
{
    if (t_self == NULL || t_slot >= t_self->size) return;
    t_self->slots[t_slot] = t_value;
}

uint32_t BC_Tape_GetAt(const BC_Tape* t_self, uint32_t t_slot)
{
    if (t_self == NULL || t_slot >= t_self->size) return 0;
    return t_self->slots[t_slot];
}

void BC_Tape_HeadInc(BC_Tape* t_self, uint32_t t_amount)
{
    if (t_self == NULL) return;
    t_self->head += t_amount;
}

void BC_Tape_HeadDec(BC_Tape* t_self, uint32_t t_amount)
{
    if (t_self == NULL) return;
    t_self->head -= t_amount;
}

void BC_Tape_SlotInc(BC_Tape* t_self, uint32_t t_amount)
{
    if (t_self == NULL || t_self->slots == NULL || t_self->head >= t_self->size) return;
    t_self->slots[t_self->head] += t_amount;
}

void BC_Tape_SlotDec(BC_Tape* t_self, uint32_t t_amount)
{
    if (t_self == NULL || t_self->slots == NULL || t_self->head >= t_self->size) return;
    t_self->slots[t_self->head] -= t_amount;
}

void BC_Tape_HeadSet(BC_Tape* t_self, uint32_t t_head)
{
    if (t_self == NULL) return;
    t_self->head = t_head;
}

uint32_t BC_Tape_HeadGet(BC_Tape* t_self)
{
    if (t_self == NULL) return 0;
    return t_self->head;
}

void BC_Tape_SlotSet(BC_Tape* t_self, uint32_t t_slot)
{
    if (t_self == NULL || t_self->slots == NULL || t_self->head >= t_self->size) return;
    t_self->slots[t_self->head] = t_slot;
}

uint32_t BC_Tape_SlotGet(BC_Tape* t_self)
{
    if (t_self == NULL || t_self->slots == NULL || t_self->head >= t_self->size) return 0;
    return t_self->slots[t_self->head];
}