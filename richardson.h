#ifndef RICHARDSON_H
#define RICHARDSON_H

// Функция для решения СЛАУ Ax = b методом Ричардсона
// matrix: матрица A (должна быть положительно определенной)
// b: вектор правой части
// x: вектор решения (используется как начальное приближение и возвращает результат)
// n: размерность системы (n x n)
// tau: параметр релаксации
// tolerance: требуемая точность
// max_iterations: максимальное число итераций
void richardson_solver(double **matrix, double *b, double *x, int n, double tau, double tolerance, int max_iterations);

#endif