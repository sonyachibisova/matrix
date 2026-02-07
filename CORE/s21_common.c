#include "../s21_matrix.h"

int is_matrix_valid(matrix_t *A) {
    return (A != NULL && A->matrix != NULL && 
            A->rows > 0 && A->columns > 0);
}

int matrix_add_sub(matrix_t *A, matrix_t *B, matrix_t *result, int is_addition) {
    if (!is_matrix_valid(A) || !is_matrix_valid(B) || result == NULL) {
        return 1;
    }
    
    if (A->rows != B->rows || A->columns != B->columns) {
        return 2;
    }
    
    int create_status = s21_create_matrix(A->rows, A->columns, result);
    if (create_status != 0) {
        return 1;
    }
    
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
            if (is_addition) {
                result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
            } else {
                result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
            }
        }
    }
    
    return 0;
}