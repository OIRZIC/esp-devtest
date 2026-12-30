/* Included at the end of tasks.c, where TCB_t is visible. */
#include <stddef.h>
#include "asm-offsets.h"

_Static_assert(offsetof(TCB_t, pxTopOfStack) == TCB_TOP_OF_STACK_OFF,
               "update TCB_TOP_OF_STACK_OFF in asm-offsets.h");
_Static_assert(offsetof(TCB_t, pxEndOfStack) == TCB_END_OF_STACK_OFF,
               "update TCB_END_OF_STACK_OFF in asm-offsets.h");
