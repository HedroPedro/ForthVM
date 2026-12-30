#include "memory.h"

void *reallocate(void *ptr, size_t old_size, size_t new_size) {
    if (new_size == 0) {
        free(ptr);
        return NULL;
    }

    void *result = realloc(ptr, new_size);
    if (result == NULL) {
        fprintf(stderr, "Could not reallocate from %u to %u\n", old_size, new_size);
        exit(1);
    }
    return result;
}

