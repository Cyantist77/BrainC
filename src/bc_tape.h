#ifndef _BC_TAPE_H
#define _BC_TAPE_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define BC_NULL_TAPE ((BC_Tape){0})

typedef struct BC_Tape {

    uint32_t* slots;
    uint32_t head;
    size_t size;

} BC_Tape;

BC_Tape* BC_Tape_New(size_t t_size);
void BC_Tape_Free(BC_Tape* t_self);

bool BC_Tape_SetSize(BC_Tape* t_self, size_t t_new_size);
size_t BC_Tape_GetSize(const BC_Tape* t_self);

void BC_Tape_SetAt(const BC_Tape* t_self, uint32_t t_slot, uint32_t t_value);
uint32_t BC_Tape_GetAt(const BC_Tape* t_self, uint32_t t_slot);

void BC_Tape_HeadInc(BC_Tape* t_self, uint32_t t_amount);
void BC_Tape_HeadDec(BC_Tape* t_self, uint32_t t_amount);
void BC_Tape_SlotInc(BC_Tape* t_self, uint32_t t_amount);
void BC_Tape_SlotDec(BC_Tape* t_self, uint32_t t_amount);

void BC_Tape_HeadSet(BC_Tape* t_self, uint32_t t_head);
uint32_t BC_Tape_HeadGet(BC_Tape* t_self);

void BC_Tape_SlotSet(BC_Tape* t_self, uint32_t t_slot);
uint32_t BC_Tape_SlotGet(BC_Tape* t_self);

#endif