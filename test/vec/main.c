#include <unity.h>
#include "vec.h"
#include <stdlib.h>

DEF_VEC(float)
DEF_VEC(int)

void setUp() {
}

void tearDown() {
}

void test_push_back_int() {
    Vec_int v;
    if (vec_int_init(&v) != VEC_OK) {
        TEST_FAIL_MESSAGE("Failed to create vec.");
    }
    for (int n = 0; n < 1000000; ++n) {
        if (vec_int_push(&v, n) != VEC_OK) {
            TEST_FAIL_MESSAGE("Failed to push 100000 ints.");
        }
    }
    if (vec_int_destroy(&v) != VEC_OK) {
        TEST_FAIL_MESSAGE("Failed to destroy vector.");
    }
    if (v.ptr != NULL) {
        TEST_FAIL_MESSAGE("Pointer wasn't set to NULL.");
    }
    if (v.length != 0) {
        TEST_FAIL_MESSAGE("Length wasn't zeroed out.");
    }
    if (v.capacity != 0) {
        TEST_FAIL_MESSAGE("Capacity wasn't zeroed out.");
    }
}

void test_push_back_float() {
    Vec_float v;
    if (vec_float_init(&v) != VEC_OK) {
        TEST_FAIL_MESSAGE("Failed to create vec.");
    }
    for (float n = 0; n < 1000000; ++n) {
        if (vec_float_push(&v, n) != VEC_OK) {
            TEST_FAIL_MESSAGE("Failed to push 100000 floats.");
        }
    }
    if (vec_float_destroy(&v) != VEC_OK) {
        TEST_FAIL_MESSAGE("Failed to destroy vector.");
    }
    if (v.ptr != NULL) {
        TEST_FAIL_MESSAGE("Pofloater wasn't set to NULL.");
    }
    if (v.length != 0) {
        TEST_FAIL_MESSAGE("Length wasn't zeroed out.");
    }
    if (v.capacity != 0) {
        TEST_FAIL_MESSAGE("Capacity wasn't zeroed out.");
    }
}


int main() {
    UNITY_BEGIN();
    RUN_TEST(test_push_back_int);
    RUN_TEST(test_push_back_float);
    return UNITY_END();
}
