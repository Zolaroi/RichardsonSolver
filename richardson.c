#include "richardson.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void matrix_vector_mult(double **A, double *x, double *y, int n) {
    for (int i = 0; i < n; i++) {
        y[i] = 0.0;
        for (int j = 0; j < n; j++) {
            y[i] += A[i][j] * x[j];
        }
    }
}

double calculate_residual_norm(double *r, int n) {
    double norm_sq = 0.0;
    for (int i = 0; i < n; i++) {
        norm_sq += r[i] * r[i];
    }
    return sqrt(norm_sq);
}

void richardson_solver(double **A, double *b, double *x, int n, double tau, double tolerance, int max_iterations) {
    double *Ax = (double *)calloc(n, sizeof(double));
    double *residual = (double *)calloc(n, sizeof(double));

    if (Ax == NULL || residual == NULL) {
        fprintf(stderr, "Ошибка выделения памяти!\n");
        exit(1);
    }

    double residual_norm;

    printf("--- Метод Ричардсона (tau = %.4f) ---\n", tau);

    for (int k = 0; k < max_iterations; k++) {
        matrix_vector_mult(A, x, Ax, n);

        for (int i = 0; i < n; i++) {
            residual[i] = b[i] - Ax[i];
        }

        residual_norm = calculate_residual_norm(residual, n);
        printf("Итерация %d: Норма невязки = %.6e\n", k + 1, residual_norm);

        if (residual_norm < tolerance) {
            printf("Сходимость достигнута за %d итераций.\n", k + 1);
            break;
        }

        for (int i = 0; i < n; i++) {
            x[i] += tau * residual[i];
        }

        if (k == max_iterations - 1) {
            printf("Превышено максимальное число итераций (%d).\n", max_iterations);
        }
    }

    free(Ax);
    free(residual);
}