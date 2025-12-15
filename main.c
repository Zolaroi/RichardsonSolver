#include <stdio.h>
#include <stdlib.h>
#include "richardson.h"

int main() {
    int n = 3; // Размерность системы 3x3

    // Положительно определенная матрица A (пример)
    // A = [[4, 1, 1], [1, 5, 2], [1, 2, 3]]
    double **A = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        A[i] = (double *)malloc(n * sizeof(double));
    }

    A[0][0] = 4.0; A[0][1] = 1.0; A[0][2] = 1.0;
    A[1][0] = 1.0; A[1][1] = 5.0; A[1][2] = 2.0;
    A[2][0] = 1.0; A[2][1] = 2.0; A[2][2] = 3.0;

    // Вектор правой части b. Если x_true = [1, 1, 1], то b = Ax_true = [6, 8, 6]
    double b[] = {6.0, 8.0, 6.0};

    // Начальное приближение x^0 (нулевой вектор)
    double x[] = {0.0, 0.0, 0.0};

    // Параметры метода
    double tau = 0.15; // Подходящий tau для сходимости
    double tolerance = 1e-6;
    int max_iterations = 100;

    // Вызов решателя
    richardson_solver(A, b, x, n, tau, tolerance, max_iterations);

    // Вывод результата
    printf("\nФинальное решение X:\n");
    for (int i = 0; i < n; i++) {
        printf("X[%d] = %.6f\n", i, x[i]);
    }
    // Ожидаемый ответ: [1, 1, 1]

    // Очистка памяти
    for (int i = 0; i < n; i++) {
        free(A[i]);
    }
    free(A);

    return 0;
}