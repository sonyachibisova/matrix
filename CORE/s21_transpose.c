#include "../s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *result) {
    if (!is_matrix_valid(A) || result == NULL) {
        return 1;
    }
    
    int create_status = s21_create_matrix(A->columns, A->rows, result);
    if (create_status != 0) {
        return 1; 
    }
    
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
            result->matrix[j][i] = A->matrix[i][j];
        }
    }
    
    return 0;  
}