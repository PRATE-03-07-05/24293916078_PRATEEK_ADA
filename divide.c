#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* allocate a square matrix (flat array) of size n x n */
int* alloc_matrix(int n) {
    int* m = (int*)malloc(sizeof(int) * n * n);
    if (!m) {
        fprintf(stderr, "Memory allocation failed for %d x %d matrix\n", n, n);
        exit(EXIT_FAILURE);
    }
    return m;
}

/* free matrix */
void free_matrix(int* m) {
    free(m);
}

/* next power of two >= x */
int next_power_of_two(int x) {
    int p = 1;
    while (p < x) p <<= 1;
    return p;
}

/* zero a n x n block */
void zero_block(int* M, int n, int stride) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            M[i * stride + j] = 0;
}

/* add src into dest: dest += src */
void add_into(int* dest, int* src, int n, int dest_stride, int src_stride) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            dest[i * dest_stride + j] += src[i * src_stride + j];
}

/* recursive divide-and-conquer multiplication */
void recursive_multiply(int* A, int* B, int* C, int n, int strideA, int strideB, int strideC) {
    if (n == 1) {
        C[0] += A[0] * B[0];
        return;
    }

    int k = n / 2;

    int *A11 = A;
    int *A12 = A + k;
    int *A21 = A + k * strideA;
    int *A22 = A + k * strideA + k;

    int *B11 = B;
    int *B12 = B + k;
    int *B21 = B + k * strideB;
    int *B22 = B + k * strideB + k;

    int *C11 = C;
    int *C12 = C + k;
    int *C21 = C + k * strideC;
    int *C22 = C + k * strideC + k;

    zero_block(C11, k, strideC);
    zero_block(C12, k, strideC);
    zero_block(C21, k, strideC);
    zero_block(C22, k, strideC);

    int* T = alloc_matrix(k);

    recursive_multiply(A11, B11, C11, k, strideA, strideB, strideC);
    zero_block(T, k, k);
    recursive_multiply(A12, B21, T, k, strideA, strideB, k);
    add_into(C11, T, k, strideC, k);

    recursive_multiply(A11, B12, C12, k, strideA, strideB, strideC);
    zero_block(T, k, k);
    recursive_multiply(A12, B22, T, k, strideA, strideB, k);
    add_into(C12, T, k, strideC, k);

    recursive_multiply(A21, B11, C21, k, strideA, strideB, strideC);
    zero_block(T, k, k);
    recursive_multiply(A22, B21, T, k, strideA, strideB, k);
    add_into(C21, T, k, strideC, k);

    recursive_multiply(A21, B12, C22, k, strideA, strideB, strideC);
    zero_block(T, k, k);
    recursive_multiply(A22, B22, T, k, strideA, strideB, k);
    add_into(C22, T, k, strideC, k);

    free_matrix(T);
}

/* multiply two n x n matrices using divide-and-conquer method */
void multiply_divide_conquer(int* A, int* B, int* C, int n) {
    int m = next_power_of_two(n);

    int* Ap = alloc_matrix(m);
    int* Bp = alloc_matrix(m);
    int* Cp = alloc_matrix(m);

    for (int i = 0; i < m * m; i++) Ap[i] = Bp[i] = Cp[i] = 0;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            Ap[i * m + j] = A[i * n + j];
            Bp[i * m + j] = B[i * n + j];
        }

    recursive_multiply(Ap, Bp, Cp, m, m, m, m);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i * n + j] = Cp[i * m + j];

    free_matrix(Ap);
    free_matrix(Bp);
    free_matrix(Cp);
}

int main() {
    int n;
    printf("Enter matrix size n: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Invalid input.\n");
        return 1;
    }

    int* A = alloc_matrix(n);
    int* B = alloc_matrix(n);
    int* C = alloc_matrix(n);

    srand((unsigned)time(NULL));
    for (int i = 0; i < n * n; i++) {
        A[i] = rand() % 10;
        B[i] = rand() % 10;
        C[i] = 0;
    }

    clock_t start = clock();
    multiply_divide_conquer(A, B, C, n);
    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Iterative Method Time for %d x %d matrix: %f seconds\n", n, n, time_taken);

    free_matrix(A);
    free_matrix(B);
    free_matrix(C);
    return 0;
}
