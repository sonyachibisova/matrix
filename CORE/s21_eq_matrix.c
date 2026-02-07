#include "../s21_matrix.h"
#include <math.h>

static int double_is_equal(double a, double b) {
    const double EPSILON = 0.999999e-6;
    return fabs(a - b) < EPSILON;
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
    
    if (A == NULL || B == NULL) {
        return FAILURE;
    }
    
    if (!is_matrix_valid(A) || !is_matrix_valid(B)) {
        return FAILURE;
    }
    
    if (A->rows != B->rows || A->columns != B->columns) {
        return FAILURE;
    }
    
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
            if (!double_is_equal(A->matrix[i][j], B->matrix[i][j])) {
                return FAILURE;  
            }
        }
    }
    
    return SUCCESS; 
}