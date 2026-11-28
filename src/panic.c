// ============================================================================
//
//      Panic
//      A simple function to print some debug info and abort.
//
// ============================================================================

#include <stdio.h>
#include <stdlib.h>

#include "panic.h"

void
panic_internal(char* file, int line)
{
        fprintf(stderr, "[ERR] Panic in %s @ %d\n", file, line);
        exit(EXIT_FAILURE);
}
