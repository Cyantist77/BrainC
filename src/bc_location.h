#ifndef _BC_LOC_H
#define _BC_LOC_H

#include <stddef.h>

#define BC_NULL_LOC ((BC_Location){0})

typedef struct BC_Location {

    const char* source_name;

    size_t column, index, line;

} BC_Location;

BC_Location BC_Location_Create(const char* t_source_name);
void BC_Location_Destroy(BC_Location* t_self);

void BC_Location_Advance(BC_Location* t_self, const char t_current_char);

#endif