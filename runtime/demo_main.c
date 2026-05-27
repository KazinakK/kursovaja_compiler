#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

#ifndef INPUT_VALUE
#define INPUT_VALUE 5
#endif

extern int32_t compiled_fn(int32_t arg);

int main(void) {
    int32_t result = compiled_fn((int32_t)INPUT_VALUE);
    printf("%" PRId32 "\n", result);
    return 0;
}
