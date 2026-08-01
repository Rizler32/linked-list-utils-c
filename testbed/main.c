#include "app/fibonacci.h"

#include <stdlib.h>
#include <stdio.h>

int main(void) {
    printf("Testing Fibonacci\n");

    const int size = 10;
    unsigned long long buf[size];
    
    fibonacci(buf, size);

    printf("Fibonacci sequence until %u\n  ", size);
    
    for (int i = 0; i < size - 1; i++)
        printf("%llu, ", buf[i]);
    printf("%llu\n", buf[size - 1]);
        
    return 0;
}
