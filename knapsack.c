
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    int weight;
    double ratio;
    int index;
} Item;

static int cmp_ratio_desc(const void *a, const void *b) {
    const Item *ia = (const Item*)a;
    const Item *ib = (const Item*)b;
    if (ia->ratio < ib->ratio) return 1;
    if (ia->ratio > ib->ratio) return -1;
    return 0;
}

/* Windows-safe printf format for size_t:
   - VS 2015+ supports %zu; older MSVC uses %Iu. */
#ifndef SIZE_T_FMT
#  if defined(_MSC_VER) && (_MSC_VER < 1900)
#    define SIZE_T_FMT "%Iu"
#  else
#    define SIZE_T_FMT "%zu"
#  endif
#endif

/* Standard-only timestamp in seconds using CPU time via clock() */
static double now_seconds(void) {
    clock_t c = clock();
    if (c == (clock_t)-1) return 0.0;
    return (double)c / (double)CLOCKS_PER_SEC;
}

static void print_items_table(const int *val, const int *wt, int n) {
    printf("\nItems (single dataset):\n");
    printf("%-8s %-8s %-8s\n", "object", "value", "weight");
    printf("%-8s %-8s %-8s\n", "------", "-----", "------");
    for (int i = 0; i < n; ++i) {
        printf("%-8d %-8d %-8d\n", i + 1, val[i], wt[i]);
    }
}

static double fractional_knapsack(const int *val, const int *wt, int n, int W, size_t *bytes_used) {
    Item *items = (Item*)malloc((size_t)n * sizeof(Item));
    if (!items) { fprintf(stderr, "Allocation failed\n"); exit(1); }
    for (int i = 0; i < n; ++i) {
        items[i].value = val[i];
        items[i].weight = wt[i];
        items[i].ratio = (wt[i] > 0) ? ((double)val[i] / (double)wt[i]) : 0.0;
        items[i].index = i;
    }
    qsort(items, (size_t)n, sizeof(Item), cmp_ratio_desc);

    double total_value = 0.0;
    int remaining = W;
    for (int i = 0; i < n && remaining > 0; ++i) {
        if (items[i].weight <= remaining) {
            total_value += (double)items[i].value;
            remaining -= items[i].weight;
        } else if (items[i].weight > 0) {
            double fraction = (double)remaining / (double)items[i].weight;
            total_value += fraction * (double)items[i].value;
            remaining = 0;
        }
    }

    *bytes_used = (size_t)n * sizeof(Item);
    free(items);
    return total_value;
}

static int knapsack_01(const int *val, const int *wt, int n, int W, size_t *bytes_used) {
    int *dp = (int*)calloc((size_t)W + 1, sizeof(int));
    if (!dp) { fprintf(stderr, "Allocation failed (dp). Try smaller capacity.\n"); exit(1); }
    for (int i = 0; i < n; ++i) {
        int wi = wt[i], vi = val[i];
        for (int w = W; w >= wi; --w) {
            int cand = dp[w - wi] + vi;
            if (cand > dp[w]) dp[w] = cand;
        }
    }
    int ans = dp[W];
    *bytes_used = ((size_t)W + 1) * sizeof(int);
    free(dp);
    return ans;
}

int main(void) {
    const int n = 8;
    int val[8] = { 60, 100, 120,  80, 30, 50, 70, 20 };
    int wt[8]  = { 10,  20,  30,  40, 50, 10, 20,  5  };

    // Show items in a table before asking for capacity
    print_items_table(val, wt, n);

    int W;
    printf("\nEnter knapsack capacity (max weight): ");
    if (scanf("%d", &W) != 1 || W < 0) {
        fprintf(stderr, "Invalid capacity\n");
        return 1;
    }

    size_t frac_bytes = 0;
    double t0 = now_seconds();
    double frac_value = fractional_knapsack(val, wt, n, W, &frac_bytes);
    double t1 = now_seconds();

    size_t z01_bytes = 0;
    double t2 = now_seconds();
    int z01_value = knapsack_01(val, wt, n, W, &z01_bytes);
    double t3 = now_seconds();

    printf("\nResults (single dataset, capacity = %d)\n", W);
    printf("Fractional Knapsack:  max value = %.6f, time = %.9f s, space ~ " SIZE_T_FMT " bytes\n",
           frac_value, t1 - t0, (size_t)frac_bytes);
    printf("0/1 Knapsack:         max value = %d,       time = %.9f s, space ~ " SIZE_T_FMT " bytes\n",
           z01_value, t3 - t2, (size_t)z01_bytes);
    return 0;
}


