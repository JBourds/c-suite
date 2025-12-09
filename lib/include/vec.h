/**
 * vec.h
 *
 * File containing the "generic" definition for a vector which
 * gets populated via macro expansion and the enum with shared
 * return codes.
 */
#pragma once

#include "vec.h"

typedef enum {
    VEC_OK,
    VEC_ALLOC,
    VEC_DEALLOC,
    VEC_DESTOYED,
    VEC_EMPTY,
} VecRC;


#define _VF(T, F) vec_##T##_##F
#define _VT(T)    Vec_##T

#define DEF_VEC(T)                                                             \
typedef struct {                                                               \
    size_t length;                                                             \
    size_t capacity;                                                           \
    T *ptr;                                                                    \
} _VT(T);                                                                      \
                                                                               \
VecRC _VF(T, print)(const _VT(T) *v) {                           \
    printf("Address: %p\n", (void *)v->ptr);                                   \
    printf("Length: %zu\n", v->length);                                        \
    printf("Capacity: %zu\n", v->capacity);                                    \
    return VEC_OK;                                                             \
}                                                                              \
                                                                               \
VecRC _VF(T, init)(_VT(T) *v) {                                  \
    v->length = 0;                                                             \
    v->capacity = 0;                                                           \
    v->ptr = NULL;                                                             \
    return VEC_OK;                                                             \
}                                                                              \
                                                                               \
VecRC _VF(T, destroy)(_VT(T) *v) {                               \
    free(v->ptr);                                                              \
    v->ptr = NULL;                                                             \
    v->length = 0;                                                             \
    v->capacity = 0;                                                           \
    return VEC_OK;                                                             \
}                                                                              \
                                                                               \
VecRC _VF(T, resize)(_VT(T) *v, size_t cap) {                    \
    if (cap == 0) {                                                            \
        free(v->ptr);                                                           \
        v->ptr = NULL;                                                         \
        v->capacity = 0;                                                       \
        v->length = 0;                                                         \
        return VEC_OK;                                                         \
    }                                                                          \
                                                                               \
    if (cap > SIZE_MAX / sizeof(T))                                            \
        return VEC_ALLOC; /* overflow */                                       \
                                                                               \
    void *p = realloc(v->ptr, cap * sizeof(T));                                \
    if (!p) return VEC_ALLOC;                                                  \
                                                                               \
    v->ptr = (T *)p;                                                           \
    v->capacity = cap;                                                         \
    if (v->length > cap) v->length = cap;                                      \
    return VEC_OK;                                                             \
}                                                                              \
                                                                               \
VecRC _VF(T, with_capacity)(_VT(T) *v, size_t cap) {             \
    _VF(T, init)(v);                                                           \
    return _VF(T, resize)(v, cap);                                             \
}                                                                              \
                                                                               \
VecRC _VF(T, push)(_VT(T) *v, T elem) {                          \
    if (v->length == v->capacity) {                                            \
        size_t newcap = v->capacity ? v->capacity * 2 : 4;                     \
        VecRC rc = _VF(T, resize)(v, newcap);                                  \
        if (rc != VEC_OK) return rc;                                           \
    }                                                                          \
    v->ptr[v->length++] = elem;                                                \
    return VEC_OK;                                                             \
}                                                                              \
                                                                               \
VecRC _VF(T, pop)(_VT(T) *v, T *out) {                           \
    if (v->length == 0)                                                        \
        return VEC_EMPTY;                                                      \
    *out = v->ptr[--v->length];                                                \
    return VEC_OK;                                                             \
}                                                                              \
                                                                               \
size_t _VF(T, len)(const _VT(T) *v) {                            \
    return v->length;                                                          \
}                                                                              \
                                                                               \
size_t _VF(T, cap)(const _VT(T) *v) {                            \
    return v->capacity;                                                        \
}
