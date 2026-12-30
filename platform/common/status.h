/* Result of every driver, bsp and middleware function that can fail. */
#ifndef STATUS_H
#define STATUS_H

typedef enum {
    STATUS_OK = 0,
    STATUS_ERROR,
    STATUS_INVALID_ARG,
    STATUS_INVALID_STATE,   /* for example, not initialised yet */
    STATUS_NOT_SUPPORTED,
    STATUS_NO_MEMORY,
    STATUS_TIMEOUT,
} status_t;

#endif
