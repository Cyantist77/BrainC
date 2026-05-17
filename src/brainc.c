#include "brainc.h"

#include <stdlib.h>
#include <string.h>

#include "bc_shell.h"
#include "bc_value.h"

BC_Context* bc_create()
{
    BC_Context* ctx = (BC_Context*)malloc(sizeof(BC_Context));
    ctx->state = BC_State_New();
    return ctx;
}

void bc_destroy(BC_Context* t_ctx)
{
    if (t_ctx == NULL) return;
    BC_State_Free(t_ctx->state);
    free(t_ctx->state);
    t_ctx->state = NULL;
}

void bc_define_builtin(BC_Context* t_ctx, const char* t_name, BC_BuiltinFunc t_func)
{
    if (t_ctx == NULL || t_ctx->state == NULL) return;
    BC_State_DefineBuiltin(t_ctx->state, t_name, t_func);
}

void bc_define_tape(BC_Context* t_ctx, const char* t_name, uint32_t t_tape_count)
{
    if (t_ctx == NULL || t_ctx->state == NULL) return;
    BC_State_DefineTape(t_ctx->state, t_name, t_tape_count, NULL); 
}

int32_t bc_run_shell(BC_Context* t_ctx)
{
    return BC_Shell_Run(t_ctx->state);
}

int32_t bc_run_file(BC_Context* t_ctx, const char* t_file_path)
{
    return BC_Engine_RunFile(t_ctx->state, t_file_path);
}

int32_t bc_run_string(BC_Context* t_ctx, const char* t_code)
{
    return BC_Engine_RunString(t_ctx->state, t_code, "<string>");
}

//

void bc_call_sub(BC_Context* t_ctx, const char* t_name)
{
    if (t_ctx == NULL || t_name == NULL) return;
    BC_Engine_CallSub(t_ctx->state, t_name);
}

bool bc_exists(BC_Context* t_ctx, const char* t_name)
{
    if (t_ctx == NULL || t_name == NULL) return false;
    return BC_State_Resolve(t_ctx->state, t_name) != NULL;
}

void bc_set_string(BC_Context* t_ctx, const char* t_name, const char* t_str)
{
    if (t_ctx == NULL || t_name == NULL) return;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    if (value == NULL) return;

    const size_t tape_len = BC_Value_GetSize(value);
    const size_t str_len = strlen(t_str);
    const size_t limit = (str_len < tape_len) ? str_len : tape_len;

    for (size_t index = 0; index < limit; index++)
    {
        const char current = t_str[index];
        BC_Value_SetAt(value, index, (uint32_t)current);
    }

    if (limit < tape_len) BC_Value_SetAt(value, limit, 0);
}

char* bc_get_string(BC_Context* t_ctx, const char* t_name)
{
    if (t_ctx == NULL || t_name == NULL) return NULL;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    if (value == NULL) return NULL;

    const size_t lenght = BC_Value_GetSize(value);
    char* result = calloc(lenght + 1, sizeof(char));
    if (result == NULL) return NULL;

    for (size_t index = 0; index < lenght; index++)
    {
        const uint32_t current = BC_Value_GetAt(value, index);
        if (current == 0) break;
        result[index] = (char)current;
    }

    return result;
}

//

void bc_set_slot(BC_Context* t_ctx, const char* t_name, uint32_t t_value)
{
    if (t_ctx == NULL || t_name == NULL) return;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    BC_Value_SlotSet(value, t_value);
}

uint32_t bc_get_slot(BC_Context* t_ctx, const char* t_name)
{
    if (t_ctx == NULL || t_name == NULL) return 0;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    return BC_Value_SlotGet(value);
}

void bc_inc_slot(BC_Context* t_ctx, const char* t_name, uint32_t t_amount)
{
    if (t_ctx == NULL || t_name == NULL) return;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    BC_Value_SlotInc(value, t_amount);
}

void bc_dec_slot(BC_Context* t_ctx, const char* t_name, uint32_t t_amount)
{
    if (t_ctx == NULL || t_name == NULL) return;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    BC_Value_SlotDec(value, t_amount);
}

void bc_set_head(BC_Context* t_ctx, const char* t_name, uint32_t t_value)
{
    if (t_ctx == NULL || t_name == NULL) return;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    BC_Value_HeadSet(value, t_value);
}

uint32_t bc_get_head(BC_Context* t_ctx, const char* t_name)
{
    if (t_ctx == NULL || t_name == NULL) return 0;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    return BC_Value_HeadGet(value);
}

void bc_inc_head(BC_Context* t_ctx, const char* t_name, uint32_t t_amount)
{
    if (t_ctx == NULL || t_name == NULL) return;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    BC_Value_HeadInc(value, t_amount);
}

void bc_dec_head(BC_Context* t_ctx, const char* t_name, uint32_t t_amount)
{
    if (t_ctx == NULL || t_name == NULL) return;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    if (value == NULL) return;
    BC_Value_HeadDec(value, t_amount);
}

void bc_set_size(BC_Context* t_ctx, const char* t_name, uint32_t t_value)
{
    if (t_ctx == NULL || t_name == NULL) return;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    if (value == NULL) return;
    BC_Value_SizeSet(value, t_value);
}

uint32_t bc_get_size(BC_Context* t_ctx, const char* t_name)
{
    if (t_ctx == NULL || t_name == NULL) return 0;
    BC_Value* value = BC_State_Resolve(t_ctx->state, t_name);
    return BC_Value_SizeGet(value);
}