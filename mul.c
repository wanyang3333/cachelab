/*
 * mul.c - Matrix multiply C = A * B
 */

#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, ii, kk;
    int s0, s1, s2, s3, s4, s5, s6, s7;
    int a;

    if (M != 32 || N != 32) {
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                int sum = 0;
                for (k = 0; k < M; k++)
                    sum += A[i][k] * B[k][j];
                C[i][j] = sum;
            }
        }
        return;
    }

    for (i = 0; i < 32; i += 8) {
        for (j = 0; j < 32; j += 8) {
            for (k = 0; k < 32; k += 8) {
                for (ii = i; ii < i + 8; ii++) {
                    if (k == 0) {
                        s0 = s1 = s2 = s3 = 0;
                        s4 = s5 = s6 = s7 = 0;
                    } else {
                        s0 = C[ii][j + 0];
                        s1 = C[ii][j + 1];
                        s2 = C[ii][j + 2];
                        s3 = C[ii][j + 3];
                        s4 = C[ii][j + 4];
                        s5 = C[ii][j + 5];
                        s6 = C[ii][j + 6];
                        s7 = C[ii][j + 7];
                    }
                    for (kk = k; kk < k + 8; kk++) {
                        a = A[ii][kk];
                        s0 += a * B[kk][j + 0];
                        s1 += a * B[kk][j + 1];
                        s2 += a * B[kk][j + 2];
                        s3 += a * B[kk][j + 3];
                        s4 += a * B[kk][j + 4];
                        s5 += a * B[kk][j + 5];
                        s6 += a * B[kk][j + 6];
                        s7 += a * B[kk][j + 7];
                    }
                    C[ii][j + 0] = s0;
                    C[ii][j + 1] = s1;
                    C[ii][j + 2] = s2;
                    C[ii][j + 3] = s3;
                    C[ii][j + 4] = s4;
                    C[ii][j + 5] = s5;
                    C[ii][j + 6] = s6;
                    C[ii][j + 7] = s7;
                }
            }
        }
    }
}

char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

void registerFunctions()
{
    registerMulFunction(mul_submit, mul_submit_desc);
    registerMulFunction(mul, mul_desc);
}

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}