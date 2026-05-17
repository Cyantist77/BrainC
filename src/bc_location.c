#include "bc_location.h"

#include <stdlib.h>
#include <string.h>

BC_Location BC_Location_Create(const char* t_source_name)
{
    BC_Location ret;

    ret.source_name = t_source_name;
    ret.column = 1;
    ret.index = 0;
    ret.line = 1;

    return ret;
}

void BC_Location_Destroy(BC_Location* t_self)
{
    if (t_self == NULL) return;
}

void BC_Location_Advance(BC_Location* t_self, const char t_current_char)
{
    if (t_self == NULL) return;

    t_self->index++;

    if (t_current_char == '\n')
    {
        t_self->column = 1;
        t_self->line++;
    }
    else
    {
        t_self->column++;
    }
}
