#include <stdio.h>

#define MAX 10

/* ─── Function declarations ──────────────────────────── */
void read_matrix(int mat[MAX][MAX], int rows, int cols, const char *name);
void print_matrix(int mat[MAX][MAX], int rows, int cols, const char *name);
void add_matrices(int A[MAX][MAX], int B[MAX][MAX], int R[MAX][MAX], int rows, int cols);
void multiply_matrices(int A[MAX][MAX], int B[MAX][MAX], int R[MAX][MAX], int rA, int cA, int cB);
void transpose_matrix(int A[MAX][MAX], int T[MAX][MAX], int rows, int cols);

/* ─── Read matrix from user input ────────────────────── */
void read_matrix(int mat[MAX][MAX], int rows, int cols, const char *name) {
    printf("Enter elements of %s (%dx%d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            printf("  [%d][%d]: ", i, j);
            scanf("%d", &mat[i][j]);
        }
}

/* ─── Print a matrix with label ──────────────────────── */
void print_matrix(int mat[MAX][MAX], int rows, int cols, const char *name) {
    printf("\n%s:\n", name);
    for (int i = 0; i < rows; i++) {
        printf("  [ ");
        for (int j = 0; j < cols; j++)
            printf("%4d ", mat[i][j]);
        printf("]\n");
    }
}

/* ─── Matrix Addition: R = A + B ─────────────────────── */
/* Requirement: A and B must have the same dimensions.    */
void add_matrices(int A[MAX][MAX], int B[MAX][MAX], int R[MAX][MAX],
                  int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            R[i][j] = A[i][j] + B[i][j];
}

/* ─── Matrix Multiplication: R = A × B ───────────────── */
/* A is (rA × cA), B is (cA × cB), R is (rA × cB).      */
void multiply_matrices(int A[MAX][MAX], int B[MAX][MAX], int R[MAX][MAX],
                       int rA, int cA, int cB) {
    /* Zero-initialise result first */
    for (int i = 0; i < rA; i++)
        for (int j = 0; j < cB; j++)
            R[i][j] = 0;

    for (int i = 0; i < rA; i++)
        for (int j = 0; j < cB; j++)
            for (int k = 0; k < cA; k++)
                R[i][j] += A[i][k] * B[k][j];
}

/* ─── Matrix Transpose: T = Aᵀ ───────────────────────── */
/* If A is (rows × cols), T is (cols × rows).             */
void transpose_matrix(int A[MAX][MAX], int T[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            T[j][i] = A[i][j];
}

/* ─── Main ────────────────────────────────────────────── */
int main(void) {
    int A[MAX][MAX], B[MAX][MAX], R[MAX][MAX], T[MAX][MAX];
    int choice, rows, cols, rA, cA, rB, cB;

    printf("=== Matrix Operations ===\n");
    printf("1. Matrix Addition\n");
    printf("2. Matrix Multiplication\n");
    printf("3. Transpose\n");
    printf("Choose an operation (1-3): ");
    scanf("%d", &choice);

    switch (choice) {

        /* ── Addition ── */
        case 1:
            printf("\nEnter dimensions (rows cols): ");
            scanf("%d %d", &rows, &cols);

            read_matrix(A, rows, cols, "Matrix A");
            read_matrix(B, rows, cols, "Matrix B");

            add_matrices(A, B, R, rows, cols);

            print_matrix(A, rows, cols, "Matrix A");
            print_matrix(B, rows, cols, "Matrix B");
            print_matrix(R, rows, cols, "A + B");
            break;

        /* ── Multiplication ── */
        case 2:
            printf("\nEnter dimensions of A (rows cols): ");
            scanf("%d %d", &rA, &cA);
            printf("Enter columns of B (rows must equal %d): ", cA);
            scanf("%d", &cB);
            rB = cA;   /* inner dimensions must match */

            read_matrix(A, rA, cA, "Matrix A");
            read_matrix(B, rB, cB, "Matrix B");

            multiply_matrices(A, B, R, rA, cA, cB);

            print_matrix(A, rA, cA, "Matrix A");
            print_matrix(B, rB, cB, "Matrix B");
            print_matrix(R, rA, cB, "A × B");
            break;

        /* ── Transpose ── */
        case 3:
            printf("\nEnter dimensions (rows cols): ");
            scanf("%d %d", &rows, &cols);

            read_matrix(A, rows, cols, "Matrix A");
            transpose_matrix(A, T, rows, cols);

            print_matrix(A, rows,  cols,  "Matrix A");
            print_matrix(T, cols,  rows,  "Transpose Aᵀ");
            break;

        default:
            printf("Invalid choice.\n");
    }

    return 0;
}
