#include "../s21_matrix.h"

int is_matrix_valid(const matrix_t *A) {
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

int copy_matrix(const matrix_t *src, matrix_t *dst) {
    if (!is_matrix_valid(src) || dst == NULL) return 0;
    
    int status = s21_create_matrix(src->rows, src->columns, dst);
    if (status != 0) return 0;
    
    for (int i = 0; i < src->rows; i++) {
        for (int j = 0; j < src->columns; j++) {
            dst->matrix[i][j] = src->matrix[i][j];
        }
    }
    
    return 1;
}

double gaussian_determinant(matrix_t *A) {
    int n = A->rows;
    double det = 1.0;
    
    matrix_t U;
    if (!copy_matrix(A, &U)) return 0.0;
    
    for (int i = 0; i < n; i++) {
        double max_val = fabs(U.matrix[i][i]);
        int max_row = i;
        
        for (int k = i + 1; k < n; k++) {
            if (fabs(U.matrix[k][i]) > max_val) {
                max_val = fabs(U.matrix[k][i]);
                max_row = k;
            }
        }
        
        if (fabs(max_val) < 1e-12) {
            det = 0.0;
            break;
        }
        
        if (max_row != i) {
            for (int j = i; j < n; j++) {
                double temp = U.matrix[i][j];
                U.matrix[i][j] = U.matrix[max_row][j];
                U.matrix[max_row][j] = temp;
            }
            det *= -1.0; 
        }

        det *= U.matrix[i][i];
        
        for (int k = i + 1; k < n; k++) {
            double factor = U.matrix[k][i] / U.matrix[i][i];
            
            for (int j = i; j < n; j++) {
                U.matrix[k][j] -= factor * U.matrix[i][j];
            }
        }
    }
    
    s21_remove_matrix(&U);
    return det;
}

int get_minor(const matrix_t *A, int row_to_remove, int col_to_remove, matrix_t *minor) {
    if (!is_matrix_valid(A) || A->rows != A->columns || minor == NULL) {
        return 0;
    }
    
    int n = A->rows;
    int status = s21_create_matrix(n - 1, n - 1, minor);
    if (status != 0) return 0;
    
    int mi = 0, mj = 0;
    for (int i = 0; i < n; i++) {
        if (i == row_to_remove) continue;
        
        mj = 0;
        for (int j = 0; j < n; j++) {
            if (j == col_to_remove) continue;
            
            minor->matrix[mi][mj] = A->matrix[i][j];
            mj++;
        }
        mi++;
    }
    
    return 1;
}

int inverse_1x1(const matrix_t *A, matrix_t *result) {
    if (fabs(A->matrix[0][0]) < 1e-12) {
        return 2;
    }
    
    int status = s21_create_matrix(1, 1, result);
    if (status != 0) return 1;
    
    result->matrix[0][0] = 1.0 / A->matrix[0][0];
    return 0;
}

int inverse_general(matrix_t *A, matrix_t *result) {
    double det;
    int det_status = s21_determinant(A, &det);
    if (det_status != 0) return 1;
    
    if (fabs(det) < 1e-12) {
        return 2;
    }
    
    matrix_t comps;
    int comps_status = s21_calc_complements(A, &comps);
    if (comps_status != 0) {
        return 1;
    }
    
    matrix_t transposed;
    int transpose_status = s21_transpose(&comps, &transposed);
    s21_remove_matrix(&comps);
    
    if (transpose_status != 0) {
        return 1;
    }
    
    int mult_status = s21_mult_number(&transposed, 1.0 / det, result);
    s21_remove_matrix(&transposed);
    
    if (mult_status != 0) {
        return 1;
    }
    
    return 0;
}