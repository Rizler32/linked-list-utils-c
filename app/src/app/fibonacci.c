#include "app/fibonacci.h"

static void _fibonacci(unsigned long long* buf, int i, int n, int a, int b) {
    if (i == n) return;

    buf[i] = a + b;
    _fibonacci(buf, i + 1, n, b, buf[i]);
}

void fibonacci(unsigned long long* buf, int n) {
    if (n <= 0) return;
    buf[0] = 1;
    
    if (n == 1) return;
    buf[1] = 1;

    _fibonacci(buf, 2, n, 1, 1);
}
