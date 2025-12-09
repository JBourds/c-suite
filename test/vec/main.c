#include <unity.h>
#include "vec.h"


void setUp() {
}

void tearDown() {
}

int main() {
    UNITY_BEGIN();
    Vec v = {
        .length = 5,
        .capacity = 10,
        .ptr = (void*) 0xDEADBEEF,
    };
    vec_print(&v);
    return UNITY_END();
}
