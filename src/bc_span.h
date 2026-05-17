#ifndef _BC_SPAN_H
#define _BC_SPAN_H

#include <stddef.h>

#include "bc_location.h"

#define BC_NULL_POS ((BC_Position){0})
#define BC_NULL_SPAN ((BC_Span){0})

typedef struct BC_Position {

    size_t column, index, line;

} BC_Position;

typedef struct BC_Span {

    const char* source_name;
    BC_Position start, end;

} BC_Span;

BC_Span BC_Span_Create(const char* t_source_name);
void BC_Span_Destroy(BC_Span* t_self);

BC_Span BC_Span_Union(const BC_Span t_self, const BC_Span t_other);

void BC_Span_SetPositionStart(BC_Span* t_self, const BC_Location t_start);
void BC_Span_SetPositionEnd(BC_Span* t_self, const BC_Location t_end);

#endif