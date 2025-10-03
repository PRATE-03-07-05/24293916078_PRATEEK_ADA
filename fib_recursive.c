#include <stdio.h>
#include <time.h>

// Global variable to track maximum stack depth
long long max_stack_bytes = 0;

long long fib_recursive(int n, char *base) {
    char local;  // lives on the stack
    long long used = base - &local;
    if (used > max_stack_bytes) {
        max_stack_bytes = used;
    }

    if (n <= 1) return n;
    return fib_recursive(n - 1, base) + fib_recursive(n - 2, base);
}

int main(void) {
    int n;
    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n < 0) return 1;

    char base;  // store base address for stack usage measurement

    clock_t start = clock();  // start timing
    long long result = fib_recursive(n, &base);
    clock_t end = clock();    // end timing

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nFibonacci(%d) = %lld\n", n, result);
    printf("Execution Time: %.6f seconds\n", time_taken);
    printf("Approx. Maximum Stack Space Used: %lld bytes\n", max_stack_bytes);

    return 0;
}
