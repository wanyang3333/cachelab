/*
 * trans.c - Matrix transpose B = A^T
 */

#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, k, t;
    int v0, v1, v2, v3, v4, v5, v6, v7;

    if (M == 32 && N == 32) {
        for (i = 0; i < 32; i += 8) {
            for (j = 0; j < 32; j += 8) {
                for (k = i; k < i + 8; k++) {
                    v0 = A[k][j + 0];
                    v1 = A[k][j + 1];
                    v2 = A[k][j + 2];
                    v3 = A[k][j + 3];
                    v4 = A[k][j + 4];
                    v5 = A[k][j + 5];
                    v6 = A[k][j + 6];
                    v7 = A[k][j + 7];
                    B[j + 0][k] = v0;
                    B[j + 1][k] = v1;
                    B[j + 2][k] = v2;
                    B[j + 3][k] = v3;
                    B[j + 4][k] = v4;
                    B[j + 5][k] = v5;
                    B[j + 6][k] = v6;
                    B[j + 7][k] = v7;
                }
            }
        }
        return;
    }

    if (M == 64 && N == 64) {
        for (i = 0; i < 64; i += 8) {
            for (j = 0; j < 64; j += 8) {
                for (k = i; k < i + 4; k++) {
                    v0 = A[k][j + 0];
                    v1 = A[k][j + 1];
                    v2 = A[k][j + 2];
                    v3 = A[k][j + 3];
                    v4 = A[k][j + 4];
                    v5 = A[k][j + 5];
                    v6 = A[k][j + 6];
                    v7 = A[k][j + 7];
                    B[j + 0][k] = v0;
                    B[j + 1][k] = v1;
                    B[j + 2][k] = v2;
                    B[j + 3][k] = v3;
                    B[j + 0][k + 4] = v4;
                    B[j + 1][k + 4] = v5;
                    B[j + 2][k + 4] = v6;
                    B[j + 3][k + 4] = v7;
                }
                for (k = j; k < j + 4; k++) {
                    v0 = B[k][i + 4];
                    v1 = B[k][i + 5];
                    v2 = B[k][i + 6];
                    v3 = B[k][i + 7];
                    v4 = A[i + 4][k];
                    v5 = A[i + 5][k];
                    v6 = A[i + 6][k];
                    v7 = A[i + 7][k];
                    B[k][i + 4] = v4;
                    B[k][i + 5] = v5;
                    B[k][i + 6] = v6;
                    B[k][i + 7] = v7;
                    B[k + 4][i + 0] = v0;
                    B[k + 4][i + 1] = v1;
                    B[k + 4][i + 2] = v2;
                    B[k + 4][i + 3] = v3;
                }
                for (k = i + 4; k < i + 8; k++) {
                    v0 = A[k][j + 4];
                    v1 = A[k][j + 5];
                    v2 = A[k][j + 6];
                    v3 = A[k][j + 7];
                    B[j + 4][k] = v0;
                    B[j + 5][k] = v1;
                    B[j + 6][k] = v2;
                    B[j + 7][k] = v3;
                }
            }
        }
        return;
    }

    for (i = 0; i < N; i += 16) {
        for (j = 0; j < M; j += 16) {
            for (k = i; k < i + 16 && k < N; k++) {
                for (t = j; t < j + 16 && t < M; t++)
                    B[t][k] = A[k][t];
            }
        }
    }
}

char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }
}

void registerFunctions()
{
    registerTransFunction(transpose_submit, transpose_submit_desc);
    registerTransFunction(trans, trans_desc);
}

int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}