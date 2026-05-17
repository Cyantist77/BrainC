#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

#include "brainc.h"
#include "bc_ui.h"

int32_t main(int32_t t_argc, const char** t_argv)
{
    BC_Context* ctx = bc_create();
    int32_t result = EXIT_SUCCESS;

    if(isatty(STDOUT_FILENO)) BC_UI_PrintBanner();

    if (t_argc > 2 && strcmp(t_argv[1], "-i") == 0)
    {
        printf("\n--- [ BrainC: Executing File ] ---\n");
        printf("Executing file '%s' (Tapes are preserved).\n", t_argv[2]);
        
        result = bc_run_file(ctx, t_argv[2]);
     
        if (result != EXIT_SUCCESS)
        {
            printf("--- [ BrainC: Executing File Failed ] ---\n");
        }
        else
        {
            printf("--- [ BrainC: Entering Interactive Mode ] ---\n");
            result = bc_run_shell(ctx);
        }
    }
    else if (t_argc > 1 && strcmp(t_argv[1], "-i") == 0)
    {
        printf("Usage: brainc [-i] <file_path>\n");
        result = EXIT_FAILURE;
    }
    else if (t_argc > 1)
    {
        result = bc_run_file(ctx, t_argv[1]);
    }
    else
    {
        printf("\n--- [ BrainC Shell v1.0 ] ---\n");
        printf("Type your code or 'exit' to quit, 'dump' to show tapes.\n");
        result = bc_run_shell(ctx);
    }

    bc_destroy(ctx);
    return result;
}