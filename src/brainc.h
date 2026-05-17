#ifndef _BC_BRAINC_H
#define _BC_BRAINC_H

#include <stdint.h>
#include <stdbool.h>

#include "bc_state.h"
#include "bc_engine.h"
#include "bc_value.h"

typedef struct BC_Context {

    BC_State* state;

} BC_Context;

BC_Context* bc_create();
void bc_destroy(BC_Context* t_ctx);

void bc_define_builtin(BC_Context* t_ctx, const char* t_name, BC_BuiltinFunc t_func);
void bc_define_tape(BC_Context* t_ctx, const char* t_name, uint32_t t_tape_count);
void bc_define_alias(BC_Context* t_ctx, const char* t_alias, const char* t_target);

int32_t bc_run_file(BC_Context* t_ctx, const char* t_file_path);
int32_t bc_run_string(BC_Context* t_ctx, const char* t_code);
int32_t bc_run_shell(BC_Context* t_ctx);

void bc_call_sub(BC_Context* t_ctx, const char* t_name);

bool bc_exists(BC_Context* t_ctx, const char* t_name);

void bc_set_string(BC_Context* t_ctx, const char* t_name, const char* t_str);
char* bc_get_string(BC_Context* t_ctx, const char* t_name);

void bc_set_slot(BC_Context* t_ctx, const char* t_name, uint32_t t_value);
uint32_t bc_get_slot(BC_Context* t_ctx, const char* t_name);

void bc_inc_slot(BC_Context* t_ctx, const char* t_name, uint32_t t_amount);
void bc_dec_slot(BC_Context* t_ctx, const char* t_name, uint32_t t_amount);

void bc_set_head(BC_Context* t_ctx, const char* t_name, uint32_t t_value);
uint32_t bc_get_head(BC_Context* t_ctx, const char* t_name);

void bc_inc_head(BC_Context* t_ctx, const char* t_name, uint32_t t_amount);
void bc_dec_head(BC_Context* t_ctx, const char* t_name, uint32_t t_amount);

void bc_set_size(BC_Context* t_ctx, const char* t_name, uint32_t t_value);
uint32_t bc_get_size(BC_Context* t_ctx, const char* t_name);

#endif