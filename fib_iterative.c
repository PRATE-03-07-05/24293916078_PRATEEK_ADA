#include <stdio.h>
#include <time.h>

long long fib_iterative(int n) {
    if (n <= 1) return n;

    long long prev2 = 0, prev1 = 1;
    for (int i = 2; i <= n; ++i) {
        long long curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

int main(void) {
    int n;
    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n < 0) return 1;

    clock_t start = clock();  // Start timing
    fib_iterative(n);         // We ignore the result intentionally
    clock_t end = clock();    // End timing

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    // Approximate space used = space for local variables (constant)
    size_t space_used = sizeof(long long) * 3 + sizeof(int);

    printf("\nExecution Time: %.6f seconds\n", time_taken);
    printf("Approx. Space Used: %zu bytes (constant space)\n", space_used);

    return 0;
}
