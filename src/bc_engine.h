#ifndef _BC_ENGINE_H
#define _BC_ENGINE_H

#include "bc_state.h"

int32_t BC_Engine_RunFile(BC_State* t_state, const char* t_file_path);
int32_t BC_Engine_RunString(BC_State* t_state, const char* t_code, const char* t_file_name);
int32_t BC_Engine_CallSub(BC_State* t_state, const char* t_sub_name);

#endif