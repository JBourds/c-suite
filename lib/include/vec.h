#pragma once

#include <stdint.h>
#include <stddef.h>

typedef struct {
    size_t length;
    size_t capacity;
    int *ptr;
} Vec;

typedef enum {
    VEC_OK,
    VEC_ALLOC,
    VEC_DEALLOC,
    VEC_DESTOYED,
    VEC_EMPTY,
} VecRC;

void vec_print(const Vec* v);

VecRC vec_init(Vec* v);

VecRC vec_with_capacity(Vec* v, size_t capacity);

VecRC vec_destroy(Vec* v);

VecRC vec_push(Vec *v, int e);

VecRC vec_pop(Vec *v, int *e);

size_t vec_len(Vec *v);

size_t vec_cap(Vec *v);
