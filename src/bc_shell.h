#ifndef _BC_SHEEl_H
#define _BC_SHEEl_H

#include <stdbool.h>

#include "bc_state.h"

int32_t BC_Shell_Run(BC_State* t_state);

void BC_Shell_Execute(BC_State* t_state, const char* t_input);

void BC_Shell_DumpState(BC_State* t_state);

bool BC_Shell_HasStatementEnd(const char* t_line);

#endif