#include "../s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
    if (!is_matrix_valid(A) || !is_matrix_valid(B) || result == NULL) {
        return 1;
    }
    
    if (A->columns != B->rows) {
        return 2;
    }
    
    int create_status = s21_create_matrix(A->rows, B->columns, result);
    if (create_status != 0) {
        return 1;  
    }
    
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < B->columns; j++) {
            result->matrix[i][j] = 0.0; 
            
            for (int k = 0; k < A->columns; k++) {
                result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
            }
        }
    }
    
    return 0;  
}