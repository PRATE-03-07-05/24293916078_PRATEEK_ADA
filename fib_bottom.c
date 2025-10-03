#include <stdio.h>
#include <time.h>

long long fib_bottom_up(int n) {
    if (n <= 1) return n;
    long long dp[n + 1];
    dp[0] = 0;
    dp[1] = 1;
    for (int i = 2; i <= n; ++i) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    return dp[n];
}

int main(void) {
    int n;
    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n < 0) return 1;

    clock_t start = clock();  // Start timing
    fib_bottom_up(n);         // Ignore result
    clock_t end = clock();    // End timing

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    // Space used = size of dp array
    size_t space_used = sizeof(long long) * (n + 1);

    printf("\nExecution Time: %.9f seconds\n", time_taken);
    printf("Approx. Space Used: %zu bytes (array only)\n", space_used);

    return 0;
}
