#include "../s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
    if (!is_matrix_valid(A) || result == NULL) {
        return 1;
    }
    
    if (A->rows != A->columns) {
        return 2;
    }
    
    int n = A->rows;
    
    if (n == 1) {
        return inverse_1x1(A, result);
    }
    
    return inverse_general(A, result);
}