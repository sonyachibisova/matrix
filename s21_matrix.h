#ifndef S21_MATRIX_H
#define S21_MATRIX_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SUCCESS 1
#define FAILURE 0

typedef struct matrix_struct {
    double** matrix;
    int rows;
    int columns;
} matrix_t;

int s21_create_matrix(int rows, int columns, matrix_t *result);

void s21_remove_matrix(matrix_t *A);
int s21_eq_matrix(matrix_t *A, matrix_t *B);
int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int s21_mult_number(matrix_t *A, double number, matrix_t *result);
int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int s21_transpose(matrix_t *A, matrix_t *result);
int s21_calc_complements(matrix_t *A, matrix_t *result);
int s21_determinant(matrix_t *A, double *result);
int s21_inverse_matrix(matrix_t *A, matrix_t *result);

int is_matrix_valid(const matrix_t *A);
int matrix_add_sub(matrix_t *A, matrix_t *B, matrix_t *result, int is_addition);
int copy_matrix(const matrix_t *src, matrix_t *dst);
double gaussian_determinant(matrix_t *A);
int get_minor(const matrix_t *A, int row_to_remove, int col_to_remove, matrix_t *minor);
int inverse_1x1(const matrix_t *A, matrix_t *result);
int inverse_general(matrix_t *A, matrix_t *result);


#endif 