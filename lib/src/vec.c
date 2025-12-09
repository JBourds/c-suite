#include "vec.h"
#include <stdio.h>

void vec_print(const Vec* v) {
    printf("Address: %p\n", v->ptr);
    printf("Length: %zu\n", v->length);
    printf("Capacity: %zu\n", v->capacity);
}
