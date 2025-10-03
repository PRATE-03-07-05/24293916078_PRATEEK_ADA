#include <stdio.h>
#include <time.h>

long long fib_memo_helper(int n, long long memo[]) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];
    memo[n] = fib_memo_helper(n - 1, memo) + fib_memo_helper(n - 2, memo);
    return memo[n];
}

int main(void) {
    int n;
    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n < 0) return 1;

    long long memo[n + 1];
    for (int i = 0; i <= n; ++i) memo[i] = -1;

    clock_t start = clock();  // Start timing
    fib_memo_helper(n, memo); // Ignore the result
    clock_t end = clock();    // End timing

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    // Space used = size of memo array + small fixed stack space for recursion
    size_t space_used = sizeof(memo) + (sizeof(int) + sizeof(long long)) * n;

    printf("\nExecution Time: %.6f seconds\n", time_taken);
    printf("Approx. Space Used: %zu bytes (array + stack frames)\n", space_used);

    return 0;
}
