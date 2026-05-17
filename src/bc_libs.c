#include "bc_libs.h"

#include <string.h>
#include <stdio.h>

bool BC_Libs_LoadNative(BC_State* t_state, const char* t_lib_name)
{
    if (strcmp(t_lib_name, "std_io") == 0)
    {
        BC_State_DefineBuiltin(t_state, "std_out_txt", BC_Libs_StdOutTxt);
        BC_State_DefineBuiltin(t_state, "std_out_num", BC_Libs_StdOutNum);
        BC_State_DefineBuiltin(t_state, "std_in_txt", BC_Libs_StdInTxt);
        BC_State_DefineBuiltin(t_state, "std_in_num", BC_Libs_StdInNum);
        return true;
    }

    return false;
}

void BC_Libs_StdOutNum(BC_State* t_state)
{
    if (t_state == NULL) return;

    BC_Value* val = BC_State_Resolve(t_state, "std_out_num_tgt");
    printf("%d\n", BC_Value_SlotGet(val));
}

void BC_Libs_StdOutTxt(BC_State* t_state)
{
    if (t_state == NULL) return;

    BC_Value* value = BC_State_Resolve(t_state, "std_out_txt_tgt");

    for (uint32_t index = 0; index < BC_Value_GetSize(value); index++)
    {
        char current_char = (char)BC_Value_GetAt(value, index);
        if (current_char == 0) return;
        printf("%c", current_char);
    }

    printf("\n");
}

void BC_Libs_StdInNum(BC_State* t_state)
{
    if (t_state == NULL) return;
    int32_t input = 0;
    
    if (scanf("%d", &input) == 1)
    {
        BC_State_DefineTape(t_state, "std_in_num_res", 1, NULL);
        BC_Value* val = BC_State_Resolve(t_state, "std_in_num_res");
        if (val == NULL) return;
        BC_Value_SlotSet(val, input);
    }

    while (getchar() != '\n'); 
}

void BC_Libs_StdInTxt(BC_State* t_state)
{
    if (t_state == NULL) return;

    char buffer[1024];
    if (fgets(buffer, sizeof(buffer), stdin))
    {
        const uint32_t str_len = strlen(buffer);
        BC_State_DefineTape(t_state, "std_in_txt_res", str_len, NULL);

        BC_Value* val = BC_State_Resolve(t_state, "std_in_txt_res");
        if (val == NULL) return;

        for (uint32_t index = 0; index < str_len; index++)
        {
            if (buffer[index] == '\0') break;
            BC_Value_SetAt(val, index, (int32_t)buffer[index]);
        }
    }
}