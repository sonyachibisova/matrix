#include "../s21_matrix.h"

int s21_determinant(matrix_t *A, double *result) {
    const double EPSILON = 1e-12;

    if (!is_matrix_valid(A) || result == NULL) {
        return 1;
    }
    
    if (A->rows != A->columns) {
        return 2;
    }
    
    if (A->rows == 1) {
        *result = A->matrix[0][0];
        return 0;
    }
    
    if (A->rows == 2) {
        *result = A->matrix[0][0] * A->matrix[1][1] - 
                  A->matrix[0][1] * A->matrix[1][0];
        return 0;
    }
    
    *result = gaussian_determinant(A);
    
    if (fabs(*result) < EPSILON) {
        *result = 0.0;
    }
    
    return 0;
}