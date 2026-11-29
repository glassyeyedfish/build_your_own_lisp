// ============================================================================
//
//      Panic
//      A simple function to print some debug info and abort.
//
// ============================================================================


#ifndef PANIC_H
#define PANIC_H

#define panic() panic_internal(__FILE__, __LINE__);

void panic_internal(char* file, int line);

#endif
