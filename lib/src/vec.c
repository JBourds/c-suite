#include <stdlib.h>
#include <stdio.h>

#include "vec.h"

static VecRC vec_resize(Vec *v, size_t capacity);

void vec_print(const Vec* v) {
    printf("Address: %p\n", (void*) v->ptr);
    printf("Length: %zu\n", v->length);
    printf("Capacity: %zu\n", v->capacity);
}

VecRC vec_init(Vec* v) {
    v->length = 0;
    v->capacity = 0;
    v->ptr = NULL;
    return VEC_OK;
}

VecRC vec_with_capacity(Vec* v, size_t capacity) {
    VecRC rc = vec_init(v);
    if (rc != VEC_OK) {
        return rc;
    }
    return vec_resize(v, capacity);
}

VecRC vec_destroy(Vec* v) {
    if (NULL != v->ptr) {
        free(v->ptr);
        v->ptr = NULL;
    }
    v->length = 0;
    v->capacity = 0;
    return VEC_OK;
}

VecRC vec_push(Vec *v, int e) {
    if (0 == v->capacity) {
        VecRC rc = vec_resize(v, 4);
        if (rc != VEC_OK) {
            return rc;
        }
    } else if (v->length == v->capacity) {
        VecRC rc = vec_resize(v, v->capacity * 2);
        if (rc != VEC_OK) {
            return rc;
        }
    }
    v->ptr[v->length++] = e;
    return VEC_OK;
}

VecRC vec_pop(Vec *v, int *e) {
    if (v->length == 0) {
        return VEC_EMPTY;
    }
    --v->length;
    *e = v->ptr[v->length];
    return VEC_OK;
}

size_t vec_len(Vec *v) {
    return v->length;
}

size_t vec_cap(Vec *v) {
    return v->capacity;
}

VecRC vec_resize(Vec *v, size_t capacity) {
    size_t new_size = capacity * sizeof(int);
    void *p = realloc(v->ptr, new_size);
    if (NULL == p) {
        return VEC_ALLOC;
    }
    v->ptr = p;
    v->capacity = capacity;
    return VEC_OK;
}
