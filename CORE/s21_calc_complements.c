#include "../s21_matrix.h"

//вычисление матрицы алгебраических дополнений

int s21_calc_complements(matrix_t *A, matrix_t *result) {
    if (!is_matrix_valid(A) || result == NULL) {
        return 1;
    }
    
    if (A->rows != A->columns) {
        return 2;
    }
    
    int n = A->rows;
    
    if (n == 1) {
        int status = s21_create_matrix(1, 1, result);
        if (status != 0) return 1;
        result->matrix[0][0] = 1.0;  
        return 0;
    }
    
    int create_status = s21_create_matrix(n, n, result);
    if (create_status != 0) {
        return 1;
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix_t minor;
            if (!get_minor(A, i, j, &minor)) {
                s21_remove_matrix(result);
                return 1;
            }
            
            double det_minor;
            int det_status = s21_determinant(&minor, &det_minor);
            s21_remove_matrix(&minor);
            
            if (det_status != 0) {
                s21_remove_matrix(result);
                return 1;
            }
            
            result->matrix[i][j] = det_minor * (((i + j) % 2 == 0) ? 1.0 : -1.0);
        }
    }
    
    return 0;
}