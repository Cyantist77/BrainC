#include "bc_span.h"

#include <stdlib.h>

BC_Span BC_Span_Create(const char* t_source_name)
{
    BC_Span ret;

    ret.source_name = t_source_name;
    ret.start = BC_NULL_POS;
    ret.end = BC_NULL_POS;

    return ret;
}

void BC_Span_Destroy(BC_Span* t_self)
{
    if (t_self == NULL) return;
}

BC_Span BC_Span_Union(const BC_Span t_self, const BC_Span t_other)
{
    BC_Span ret = BC_Span_Create(t_self.source_name);
    ret.start = t_self.start;
    ret.end = t_other.end;
    return ret;
}

void BC_Span_SetPositionStart(BC_Span* t_self, const BC_Location t_start)
{
    if (t_self == NULL) return;
    t_self->start.column = t_start.column;
    t_self->start.index = t_start.index;
    t_self->start.line = t_start.line;
}

void BC_Span_SetPositionEnd(BC_Span* t_self, const BC_Location t_end)
{
    if (t_self == NULL) return;
    t_self->end.column = t_end.column;
    t_self->end.index = t_end.index;
    t_self->end.line = t_end.line;
}