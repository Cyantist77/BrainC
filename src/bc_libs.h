#ifndef _BC_LIBS_H
#define _BC_LIBS_H

#include <stdbool.h>

#include "bc_state.h"

void BC_Libs_StdOutTxt(BC_State* t_state);
void BC_Libs_StdOutNum(BC_State* t_state);

void BC_Libs_StdInNum(BC_State* t_state);
void BC_Libs_StdInTxt(BC_State* t_state);

bool BC_Libs_LoadNative(BC_State* t_state, const char* t_lib_name);

#endif