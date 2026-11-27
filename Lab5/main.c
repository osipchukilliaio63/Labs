#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 8
#define N 7

// Operation counters to analyze algorithm behavior for the lab report
long long comparisons = 0;
long long swaps = 0;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
    swaps++;
}

// Quicksort (Hoare's partition scheme) for a column in non-increasing order
void quickSortColumn(int A[M][N], int col, int left, int right) {
    int i = left;
    int j = right;
    int pivot = A[(left + right) / 2][col];

    while (i <= j) {
        while (++comparisons && A[i][col] > pivot) {
            i++;
        }
        while (++comparisons && A[j][col] < pivot) {
            j--;
        }

        if (i <= j) {
            if (i != j) {
                swap(&A[i][col], &A[j][col]);
            }
            i++;
            j--;
        }
    }

    if (left < j) {
        quickSortColumn(A, col, left, j);
    }
    if (i < right) {
        quickSortColumn(A, col, i, right);
    }
}

void printMatrix(int A[M][N]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            printf("%4d ", A[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void runTest(const char *testName, int A[M][N]) {
    printf("============================================================\n");
    printf("TEST: %s\n", testName);
    printf("============================================================\n");
    printf("Initial matrix A[%d][%d]:\n", M, N);
    printMatrix(A);

    comparisons = 0;
    swaps = 0;

    for (int j = 0; j < N; j++) {
        quickSortColumn(A, j, 0, M - 1);
    }

    printf("Sorted matrix (non-increasing order):\n");
    printMatrix(A);
    printf("Statistics: comparisons = %lld, swaps = %lld\n\n", comparisons, swaps);
}

int main() {
    int A[M][N];
    srand((unsigned int)time(NULL));

    // 1. Already sorted initial state (columns in non-increasing order)
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = (M - i) * 10 + j;
        }
    }
    runTest("1. Already sorted state (non-increasing)", A);

    // 2. Unsorted initial state (random numbers)
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = rand() % 41 - 20;
        }
    }
    runTest("2. Unsorted state (random numbers)", A);

    // 3. Reverse sorted initial state (columns in increasing order)
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = (i + 1) * 10 + j;
        }
    }
    runTest("3. Reverse sorted state (increasing)", A);

    return 0;
}
