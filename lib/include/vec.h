#pragma once

#include <stdint.h>
#include <stddef.h>

typedef struct {
    size_t length;
    size_t capacity;
    void *ptr;
} Vec;

void vec_print(const Vec* v);
