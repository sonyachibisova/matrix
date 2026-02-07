#include "tcases.h"


START_TEST(test_create_matrix_normal) {
    matrix_t mat;
    int status = s21_create_matrix(3, 4, &mat);
    
    ck_assert_int_eq(status, 0);  
    ck_assert_int_eq(mat.rows, 3);
    ck_assert_int_eq(mat.columns, 4);
    ck_assert_ptr_nonnull(mat.matrix);   
    for (int i = 0; i < 3; i++) {
        ck_assert_ptr_nonnull(mat.matrix[i]);
    } 
    s21_remove_matrix(&mat);
}
END_TEST


START_TEST(test_create_matrix_1x1) {
    matrix_t mat;
    int status = s21_create_matrix(1, 1, &mat);
    
    ck_assert_int_eq(status, 0);
    ck_assert_int_eq(mat.rows, 1);
    ck_assert_int_eq(mat.columns, 1);
    ck_assert_ptr_nonnull(mat.matrix);
    ck_assert_ptr_nonnull(mat.matrix[0]);
    
    s21_remove_matrix(&mat);
}
END_TEST

START_TEST(test_create_matrix_zero_rows) {
    matrix_t mat;
    int status = s21_create_matrix(0, 5, &mat);
    
    ck_assert_int_eq(status, 1);  
}
END_TEST

START_TEST(test_create_matrix_negative_columns) {
    matrix_t mat;
    int status = s21_create_matrix(3, -2, &mat);
    
    ck_assert_int_eq(status, 1); 
}
END_TEST

START_TEST(test_create_matrix_null_result) {
    int status = s21_create_matrix(3, 3, NULL);
    ck_assert_int_eq(status, 1);  
}
END_TEST

START_TEST(test_create_matrix_large) {
    matrix_t mat;
    int status = s21_create_matrix(100, 100, &mat);
    
    ck_assert_int_eq(status, 0);
    ck_assert_int_eq(mat.rows, 100);
    ck_assert_int_eq(mat.columns, 100);
    ck_assert_ptr_nonnull(mat.matrix);
    
    s21_remove_matrix(&mat);
}
END_TEST

START_TEST(test_create_matrix_double_create) {
    matrix_t mat;
    
    int status1 = s21_create_matrix(2, 2, &mat);
    ck_assert_int_eq(status1, 0);
    int status2 = s21_create_matrix(3, 3, &mat);
    ck_assert_int_eq(status2, 0);
    ck_assert_int_eq(mat.rows, 3);
    ck_assert_int_eq(mat.columns, 3);
    
    s21_remove_matrix(&mat);
}
END_TEST


START_TEST(test_create_matrix_initialization) {
    matrix_t mat;
    int status = s21_create_matrix(3, 3, &mat);
    
    ck_assert_int_eq(status, 0);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            double val = mat.matrix[i][j];
            (void)val;  
        }
    }
    
    s21_remove_matrix(&mat);
}
END_TEST


START_TEST(test_create_matrix_huge) {
    matrix_t mat;
    

    int status = s21_create_matrix(1000, 1000, &mat);
    

    if (status == 0) {
        ck_assert_int_eq(mat.rows, 1000);
        ck_assert_int_eq(mat.columns, 1000);
        ck_assert_ptr_nonnull(mat.matrix);
        s21_remove_matrix(&mat);
    } else {
        ck_assert_int_eq(status, 1);
    }
}
END_TEST


START_TEST(test_create_matrix_zero_rows_positive_columns) {
    matrix_t mat = {NULL, 121, 121};  
    int status = s21_create_matrix(0, 5, &mat);
    
    ck_assert_int_eq(status, 1);

    ck_assert_int_eq(mat.rows, 0);
    ck_assert_int_eq(mat.columns, 0);
    ck_assert_ptr_null(mat.matrix);
}
END_TEST

START_TEST(test_create_matrix_positive_rows_zero_columns) {
    matrix_t mat = {NULL, 133, 133}; 
    int status = s21_create_matrix(5, 0, &mat);
    
    ck_assert_int_eq(status, 1);
    ck_assert_int_eq(mat.rows, 0);
    ck_assert_int_eq(mat.columns, 0);
    ck_assert_ptr_null(mat.matrix);
}
END_TEST


START_TEST(test_create_matrix_zero_both) {
    matrix_t mat = {NULL, 145, 145};  
    int status = s21_create_matrix(0, 0, &mat);
    
    ck_assert_int_eq(status, 1);
    ck_assert_int_eq(mat.rows, 0);
    ck_assert_int_eq(mat.columns, 0);
    ck_assert_ptr_null(mat.matrix);
}
END_TEST

TCase* tcase_create_matrix(void) {
    TCase* tc = tcase_create("s21_create_matrix");
    
    tcase_add_test(tc, test_create_matrix_normal);
    tcase_add_test(tc, test_create_matrix_1x1);
    tcase_add_test(tc, test_create_matrix_zero_rows);
    tcase_add_test(tc, test_create_matrix_negative_columns);
    tcase_add_test(tc, test_create_matrix_null_result);
    tcase_add_test(tc, test_create_matrix_large);
    tcase_add_test(tc, test_create_matrix_double_create);
    tcase_add_test(tc, test_create_matrix_initialization);
    tcase_add_test(tc, test_create_matrix_huge);
    tcase_add_test(tc, test_create_matrix_zero_rows_positive_columns);
    tcase_add_test(tc, test_create_matrix_positive_rows_zero_columns);
    tcase_add_test(tc, test_create_matrix_zero_both);
    
    return tc;
}


START_TEST(test_eq_matrix_equal) {
    matrix_t A, B;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);
    
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            A.matrix[i][j] = i + j + 0.123456;
            B.matrix[i][j] = i + j + 0.123456;
        }
    }
    
    ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST


START_TEST(test_eq_matrix_different_size) {
    matrix_t A, B;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(3, 3, &B);
    
    ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST


START_TEST(test_eq_matrix_different_elements) {
    matrix_t A, B;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);
    
    A.matrix[0][0] = 1.0;
    B.matrix[0][0] = 1.000001;  
    
    ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST


START_TEST(test_eq_matrix_within_precision) {
    matrix_t A, B;
    s21_create_matrix(1, 1, &A);
    s21_create_matrix(1, 1, &B);
    
    A.matrix[0][0] = 1.123456789;
    B.matrix[0][0] = 1.123456;  
    
    ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST


START_TEST(test_eq_matrix_null) {
    matrix_t A;
    s21_create_matrix(2, 2, &A);
    
    ck_assert_int_eq(s21_eq_matrix(NULL, &A), FAILURE);
    ck_assert_int_eq(s21_eq_matrix(&A, NULL), FAILURE);
    ck_assert_int_eq(s21_eq_matrix(NULL, NULL), FAILURE);
    
    s21_remove_matrix(&A);
}
END_TEST


START_TEST(test_eq_matrix_invalid) {
    matrix_t A = {NULL, 2, 2};
    matrix_t B = {NULL, 2, 2};
    
    ck_assert_int_eq(s21_eq_matrix(&A, &B), FAILURE);
}
END_TEST


START_TEST(test_eq_matrix_large) {
    matrix_t A, B;
    s21_create_matrix(50, 50, &A);
    s21_create_matrix(50, 50, &B);
    
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            double val = (i + j) * 0.5;
            A.matrix[i][j] = val;
            B.matrix[i][j] = val;
        }
    }
    
    ck_assert_int_eq(s21_eq_matrix(&A, &B), SUCCESS);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

TCase* tcase_eq_matrix(void) {
    TCase* tc = tcase_create("s21_eq_matrix");
    
    tcase_add_test(tc, test_eq_matrix_equal);
    tcase_add_test(tc, test_eq_matrix_different_size);
    tcase_add_test(tc, test_eq_matrix_different_elements);
    tcase_add_test(tc, test_eq_matrix_within_precision);
    tcase_add_test(tc, test_eq_matrix_null);
    tcase_add_test(tc, test_eq_matrix_invalid);
    tcase_add_test(tc, test_eq_matrix_large);
    
    return tc;
}

START_TEST(test_remove_matrix_normal) {
    matrix_t mat;
    s21_create_matrix(3, 3, &mat);
    ck_assert_ptr_nonnull(mat.matrix);
    ck_assert_int_eq(mat.rows, 3);
    ck_assert_int_eq(mat.columns, 3);
    
    s21_remove_matrix(&mat);

    ck_assert_ptr_null(mat.matrix);
    ck_assert_int_eq(mat.rows, 0);
    ck_assert_int_eq(mat.columns, 0);
}
END_TEST


START_TEST(test_remove_matrix_null) {
    matrix_t mat = {NULL, 0, 0};
    

    s21_remove_matrix(&mat);
    

    ck_assert_ptr_null(mat.matrix);
    ck_assert_int_eq(mat.rows, 0);
    ck_assert_int_eq(mat.columns, 0);
}
END_TEST

START_TEST(test_remove_matrix_double_free) {
    matrix_t mat;
    s21_create_matrix(2, 2, &mat);
    s21_remove_matrix(&mat);
    s21_remove_matrix(&mat);
    

    ck_assert_ptr_null(mat.matrix);
    ck_assert_int_eq(mat.rows, 0);
    ck_assert_int_eq(mat.columns, 0);
}
END_TEST


START_TEST(test_remove_matrix_null_pointer) {

    s21_remove_matrix(NULL);
    

    ck_assert_int_eq(1, 1);
}
END_TEST


START_TEST(test_remove_matrix_reuse) {
    matrix_t mat;
    
    for (int i = 0; i < 5; i++) {
        s21_create_matrix(i + 1, i + 1, &mat);
        ck_assert_ptr_nonnull(mat.matrix);
        s21_remove_matrix(&mat);
        ck_assert_ptr_null(mat.matrix);
    }
}
END_TEST
 
TCase* tcase_remove_matrix(void) {
    TCase* tc = tcase_create("s21_remove_matrix");
    
    tcase_add_test(tc, test_remove_matrix_normal);
    tcase_add_test(tc, test_remove_matrix_null);
    tcase_add_test(tc, test_remove_matrix_double_free);
    tcase_add_test(tc, test_remove_matrix_null_pointer);
    tcase_add_test(tc, test_remove_matrix_reuse);
    
    return tc;
}


START_TEST(test_sum_matrix_normal) {
    matrix_t A, B, result;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);
    

    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
    A.matrix[1][0] = 3.0; A.matrix[1][1] = 4.0;
    
    B.matrix[0][0] = 0.5; B.matrix[0][1] = 1.5;
    B.matrix[1][0] = 2.5; B.matrix[1][1] = 3.5;
    
    int status = s21_sum_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result.matrix[0][0], 1.5, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 3.5, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][0], 5.5, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 7.5, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST


START_TEST(test_sum_matrix_negative) {
    matrix_t A, B, result;
    s21_create_matrix(1, 3, &A);
    s21_create_matrix(1, 3, &B);
    
    A.matrix[0][0] = -1.0; A.matrix[0][1] = -2.0; A.matrix[0][2] = -3.0;
    B.matrix[0][0] = 1.0; B.matrix[0][1] = 2.0; B.matrix[0][2] = 3.0;
    
    int status = s21_sum_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result.matrix[0][0], 0.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 0.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][2], 0.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST


START_TEST(test_sum_matrix_different_size) {
    matrix_t A, B, result;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(3, 3, &B);
    
    int status = s21_sum_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 2);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST


START_TEST(test_sum_matrix_invalid_A) {
    matrix_t A = {NULL, 0, 0};
    matrix_t B, result;
    s21_create_matrix(2, 2, &B);
    
    int status = s21_sum_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 1);
    
    s21_remove_matrix(&B);
}
END_TEST


START_TEST(test_sum_matrix_null_result) {
    matrix_t A, B;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);
    
    int status = s21_sum_matrix(&A, &B, NULL);
    
    ck_assert_int_eq(status, 1);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST


START_TEST(test_sum_matrix_large) {
    matrix_t A, B, result;
    int rows = 10, cols = 10;
    s21_create_matrix(rows, cols, &A);
    s21_create_matrix(rows, cols, &B);
    

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            A.matrix[i][j] = i + j;
            B.matrix[i][j] = (i + j) * 0.5;
        }
    }
    
    int status = s21_sum_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double expected = (i + j) * 1.5;
            ck_assert_double_eq_tol(result.matrix[i][j], expected, 1e-6);
        }
    }
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST


START_TEST(test_sum_matrix_zero) {
    matrix_t A, B, result;
    s21_create_matrix(3, 3, &A);
    s21_create_matrix(3, 3, &B);
    
    
    int status = s21_sum_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            ck_assert_double_eq_tol(result.matrix[i][j], 0.0, 1e-6);
        }
    }
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST


TCase* tcase_sum_matrix(void) {
    TCase* tc = tcase_create("s21_sum_matrix");
    
    tcase_add_test(tc, test_sum_matrix_normal);
    tcase_add_test(tc, test_sum_matrix_negative);
    tcase_add_test(tc, test_sum_matrix_different_size);
    tcase_add_test(tc, test_sum_matrix_invalid_A);
    tcase_add_test(tc, test_sum_matrix_null_result);
    tcase_add_test(tc, test_sum_matrix_large);
    tcase_add_test(tc, test_sum_matrix_zero);
    
    return tc;
}

START_TEST(test_sub_matrix_normal) {
    matrix_t A, B, result;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);
    
    A.matrix[0][0] = 5.0; A.matrix[0][1] = 6.0;
    A.matrix[1][0] = 7.0; A.matrix[1][1] = 8.0;
    
    B.matrix[0][0] = 1.0; B.matrix[0][1] = 2.0;
    B.matrix[1][0] = 3.0; B.matrix[1][1] = 4.0;
    
    int status = s21_sub_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result.matrix[0][0], 4.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 4.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][0], 4.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 4.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_sub_matrix_negative) {
    matrix_t A, B, result;
    s21_create_matrix(1, 3, &A);
    s21_create_matrix(1, 3, &B);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0; A.matrix[0][2] = 3.0;
    B.matrix[0][0] = 4.0; B.matrix[0][1] = 5.0; B.matrix[0][2] = 6.0;
    
    int status = s21_sub_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result.matrix[0][0], -3.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], -3.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][2], -3.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_sub_matrix_same) {
    matrix_t A, result;
    s21_create_matrix(2, 2, &A);
    
    A.matrix[0][0] = 1.5; A.matrix[0][1] = 2.5;
    A.matrix[1][0] = 3.5; A.matrix[1][1] = 4.5;
    
    int status = s21_sub_matrix(&A, &A, &result);
    
    ck_assert_int_eq(status, 0);
    

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            ck_assert_double_eq_tol(result.matrix[i][j], 0.0, 1e-6);
        }
    }
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_sub_matrix_zero) {
    matrix_t A, B, result;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);  
    
    A.matrix[0][0] = 10.0; A.matrix[0][1] = 20.0;
    A.matrix[1][0] = 30.0; A.matrix[1][1] = 40.0;
    
    int status = s21_sub_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    

    ck_assert_double_eq_tol(result.matrix[0][0], 10.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 20.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][0], 30.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 40.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_sub_matrix_different_size) {
    matrix_t A, B, result;
    s21_create_matrix(2, 3, &A);
    s21_create_matrix(3, 2, &B);
    
    int status = s21_sub_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 2);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sub_matrix_invalid_B) {
    matrix_t A, B = {NULL, 0, 0}, result;
    s21_create_matrix(2, 2, &A);
    
    int status = s21_sub_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 1);
    
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_sub_matrix_precision) {
    matrix_t A, B, result;
    s21_create_matrix(1, 2, &A);
    s21_create_matrix(1, 2, &B);
    
    A.matrix[0][0] = 1.123456; A.matrix[0][1] = 2.123456;
    B.matrix[0][0] = 1.123455; B.matrix[0][1] = 2.123455;
    
    int status = s21_sub_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result.matrix[0][0], 0.000001, 1e-9);
    ck_assert_double_eq_tol(result.matrix[0][1], 0.000001, 1e-9);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST

TCase* tcase_sub_matrix(void) {
    TCase* tc = tcase_create("s21_sub_matrix");
    
    tcase_add_test(tc, test_sub_matrix_normal);
    tcase_add_test(tc, test_sub_matrix_negative);
    tcase_add_test(tc, test_sub_matrix_same);
    tcase_add_test(tc, test_sub_matrix_zero);
    tcase_add_test(tc, test_sub_matrix_different_size);
    tcase_add_test(tc, test_sub_matrix_invalid_B);
    tcase_add_test(tc, test_sub_matrix_precision);
    
    return tc;
}


START_TEST(test_mult_number_positive) {
    matrix_t A, result;
    s21_create_matrix(2, 2, &A);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
    A.matrix[1][0] = 3.0; A.matrix[1][1] = 4.0;
    
    int status = s21_mult_number(&A, 2.5, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result.matrix[0][0], 2.5, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 5.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][0], 7.5, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 10.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST


START_TEST(test_mult_number_negative) {
    matrix_t A, result;
    s21_create_matrix(1, 3, &A);
    
    A.matrix[0][0] = 2.0; A.matrix[0][1] = -4.0; A.matrix[0][2] = 6.0;
    
    int status = s21_mult_number(&A, -3.0, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result.matrix[0][0], -6.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 12.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][2], -18.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST


START_TEST(test_mult_number_zero) {
    matrix_t A, result;
    s21_create_matrix(2, 2, &A);
    
    A.matrix[0][0] = 100.0; A.matrix[0][1] = 200.0;
    A.matrix[1][0] = 300.0; A.matrix[1][1] = 400.0;
    
    int status = s21_mult_number(&A, 0.0, &result);
    
    ck_assert_int_eq(status, 0);
    

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            ck_assert_double_eq_tol(result.matrix[i][j], 0.0, 1e-6);
        }
    }
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST


START_TEST(test_mult_number_fraction) {
    matrix_t A, result;
    s21_create_matrix(1, 2, &A);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 3.0;
    
    int status = s21_mult_number(&A, 0.333333, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result.matrix[0][0], 0.333333, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 0.999999, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_mult_number_invalid_matrix) {
    matrix_t A = {NULL, 0, 0}, result;
    
    int status = s21_mult_number(&A, 5.0, &result);
    
    ck_assert_int_eq(status, 1);
}
END_TEST


START_TEST(test_mult_number_null_result) {
    matrix_t A;
    s21_create_matrix(2, 2, &A);
    
    int status = s21_mult_number(&A, 5.0, NULL);
    
    ck_assert_int_eq(status, 1);
    
    s21_remove_matrix(&A);
}
END_TEST


START_TEST(test_mult_number_identity) {
    matrix_t A, result;
    s21_create_matrix(3, 3, &A);
    
 
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }
    
    int status = s21_mult_number(&A, 7.0, &result);
    
    ck_assert_int_eq(status, 0);
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            double expected = (i == j) ? 7.0 : 0.0;
            ck_assert_double_eq_tol(result.matrix[i][j], expected, 1e-6);
        }
    }
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_mult_number_by_one) {
    matrix_t A, result;
    s21_create_matrix(2, 2, &A);
    
    A.matrix[0][0] = 1.5; A.matrix[0][1] = 2.5;
    A.matrix[1][0] = 3.5; A.matrix[1][1] = 4.5;
    
    int status = s21_mult_number(&A, 1.0, &result);
    
    ck_assert_int_eq(status, 0);
    
    ck_assert_double_eq_tol(result.matrix[0][0], 1.5, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 2.5, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][0], 3.5, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 4.5, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

TCase* tcase_mult_number(void) {
    TCase* tc = tcase_create("s21_mult_number");
    
    tcase_add_test(tc, test_mult_number_positive);
    tcase_add_test(tc, test_mult_number_negative);
    tcase_add_test(tc, test_mult_number_zero);
    tcase_add_test(tc, test_mult_number_fraction);
    tcase_add_test(tc, test_mult_number_invalid_matrix);
    tcase_add_test(tc, test_mult_number_null_result);
    tcase_add_test(tc, test_mult_number_identity);
    tcase_add_test(tc, test_mult_number_by_one);
    
    return tc;
}

START_TEST(test_mult_matrix_example1) {
    matrix_t A, B, result;
    s21_create_matrix(3, 2, &A);
    s21_create_matrix(2, 3, &B);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 4.0;
    A.matrix[1][0] = 2.0; A.matrix[1][1] = 5.0;
    A.matrix[2][0] = 3.0; A.matrix[2][1] = 6.0;
    
    B.matrix[0][0] = 1.0; B.matrix[0][1] = -1.0; B.matrix[0][2] = 1.0;
    B.matrix[1][0] = 2.0; B.matrix[1][1] = 3.0; B.matrix[1][2] = 4.0;
    
    int status = s21_mult_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_int_eq(result.rows, 3);
    ck_assert_int_eq(result.columns, 3);
    
    ck_assert_double_eq_tol(result.matrix[0][0], 9.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 11.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][2], 17.0, 1e-6);
    
    ck_assert_double_eq_tol(result.matrix[1][0], 12.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 13.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][2], 22.0, 1e-6);
    
    ck_assert_double_eq_tol(result.matrix[2][0], 15.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[2][1], 15.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[2][2], 27.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_mult_matrix_square) {
    matrix_t A, B, result;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
    A.matrix[1][0] = 3.0; A.matrix[1][1] = 4.0;
    
    B.matrix[0][0] = 5.0; B.matrix[0][1] = 6.0;
    B.matrix[1][0] = 7.0; B.matrix[1][1] = 8.0;
    
    int status = s21_mult_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    
    ck_assert_double_eq_tol(result.matrix[0][0], 19.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 22.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][0], 43.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 50.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_mult_matrix_identity) {
    matrix_t A, I, result;
    s21_create_matrix(3, 3, &A);
    s21_create_matrix(3, 3, &I);
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            A.matrix[i][j] = i * 3 + j + 1;
        }
    }
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            I.matrix[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }
    
    int status = s21_mult_matrix(&A, &I, &result);
    ck_assert_int_eq(status, 0);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            ck_assert_double_eq_tol(result.matrix[i][j], A.matrix[i][j], 1e-6);
        }
    }
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&I);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_mult_matrix_wrong_size) {
    matrix_t A, B, result;
    s21_create_matrix(2, 3, &A);  
    s21_create_matrix(2, 2, &B); 
    
    int status = s21_mult_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 2);  
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST


START_TEST(test_mult_matrix_zero) {
    matrix_t A, B, result;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);  
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
    A.matrix[1][0] = 3.0; A.matrix[1][1] = 4.0;
    
    int status = s21_mult_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            ck_assert_double_eq_tol(result.matrix[i][j], 0.0, 1e-6);
        }
    }
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_mult_matrix_invalid_A) {
    matrix_t A = {NULL, 0, 0}, B, result;
    s21_create_matrix(2, 2, &B);
    
    int status = s21_mult_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 1);
    
    s21_remove_matrix(&B);
}
END_TEST


START_TEST(test_mult_matrix_null_result) {
    matrix_t A, B;
    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);
    
    int status = s21_mult_matrix(&A, &B, NULL);
    
    ck_assert_int_eq(status, 1);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_mult_matrix_example2) {
    matrix_t A, B, result;
    s21_create_matrix(3, 3, &A);
    s21_create_matrix(3, 3, &B);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0; A.matrix[0][2] = 3.0;
    A.matrix[1][0] = 0.0; A.matrix[1][1] = 4.0; A.matrix[1][2] = 5.0;
    A.matrix[2][0] = 0.0; A.matrix[2][1] = 0.0; A.matrix[2][2] = 6.0;
    
    B.matrix[0][0] = 1.0; B.matrix[0][1] = 0.0; B.matrix[0][2] = 0.0;
    B.matrix[1][0] = 2.0; B.matrix[1][1] = 0.0; B.matrix[1][2] = 0.0;
    B.matrix[2][0] = 3.0; B.matrix[2][1] = 4.0; B.matrix[2][2] = 1.0;
    
    int status = s21_mult_matrix(&A, &B, &result);
    
    ck_assert_int_eq(status, 0);
    
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&B);
    s21_remove_matrix(&result);
}
END_TEST


TCase* tcase_mult_matrix(void) {
    TCase* tc = tcase_create("s21_mult_matrix");
    
    tcase_add_test(tc, test_mult_matrix_example1);
    tcase_add_test(tc, test_mult_matrix_square);
    tcase_add_test(tc, test_mult_matrix_identity);
    tcase_add_test(tc, test_mult_matrix_wrong_size);
    tcase_add_test(tc, test_mult_matrix_zero);
    tcase_add_test(tc, test_mult_matrix_invalid_A);
    tcase_add_test(tc, test_mult_matrix_null_result);
    tcase_add_test(tc, test_mult_matrix_example2);
    
    return tc;
}


START_TEST(test_transpose_example) {
    matrix_t A, result;
    s21_create_matrix(3, 2, &A);
    

    A.matrix[0][0] = 1.0; A.matrix[0][1] = 4.0;
    A.matrix[1][0] = 2.0; A.matrix[1][1] = 5.0;
    A.matrix[2][0] = 3.0; A.matrix[2][1] = 6.0;
    
    int status = s21_transpose(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_int_eq(result.rows, 2);    
    ck_assert_int_eq(result.columns, 3); 
    

    ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 2.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][2], 3.0, 1e-6);
    
    ck_assert_double_eq_tol(result.matrix[1][0], 4.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 5.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][2], 6.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST


START_TEST(test_transpose_square_symmetric) {
    matrix_t A, result;
    s21_create_matrix(3, 3, &A);
    

    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0; A.matrix[0][2] = 3.0;
    A.matrix[1][0] = 2.0; A.matrix[1][1] = 4.0; A.matrix[1][2] = 5.0;
    A.matrix[2][0] = 3.0; A.matrix[2][1] = 5.0; A.matrix[2][2] = 6.0;
    
    int status = s21_transpose(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_int_eq(result.rows, 3);
    ck_assert_int_eq(result.columns, 3);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            ck_assert_double_eq_tol(result.matrix[i][j], A.matrix[i][j], 1e-6);
        }
    }
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_transpose_square_unsymmetric) {
    matrix_t A, result;
    s21_create_matrix(2, 2, &A);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
    A.matrix[1][0] = 3.0; A.matrix[1][1] = 4.0;
    
    int status = s21_transpose(&A, &result);
    
    ck_assert_int_eq(status, 0);
    
    ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 3.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][0], 2.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 4.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_transpose_row_to_col) {
    matrix_t A, result;
    s21_create_matrix(1, 5, &A);  
    
    for (int j = 0; j < 5; j++) {
        A.matrix[0][j] = j + 1.0;
    }
    
    int status = s21_transpose(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_int_eq(result.rows, 5);    
    ck_assert_int_eq(result.columns, 1);
    
    for (int i = 0; i < 5; i++) {
        ck_assert_double_eq_tol(result.matrix[i][0], i + 1.0, 1e-6);
    }
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_transpose_double) {
    matrix_t A, T1, T2;
    s21_create_matrix(4, 3, &A);
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            A.matrix[i][j] = (i + 1) * (j + 1) * 1.5;
        }
    }
    
    int status1 = s21_transpose(&A, &T1);
    ck_assert_int_eq(status1, 0);
    
    int status2 = s21_transpose(&T1, &T2);
    ck_assert_int_eq(status2, 0);
    
    ck_assert_int_eq(T2.rows, A.rows);
    ck_assert_int_eq(T2.columns, A.columns);
    
    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < A.columns; j++) {
            ck_assert_double_eq_tol(T2.matrix[i][j], A.matrix[i][j], 1e-6);
        }
    }
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&T1);
    s21_remove_matrix(&T2);
}
END_TEST

START_TEST(test_transpose_invalid_matrix) {
    matrix_t A = {NULL, 0, 0}, result;
    
    int status = s21_transpose(&A, &result);
    
    ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_transpose_null_result) {
    matrix_t A;
    s21_create_matrix(2, 2, &A);
    
    int status = s21_transpose(&A, NULL);
    
    ck_assert_int_eq(status, 1);
    
    s21_remove_matrix(&A);
}
END_TEST

TCase* tcase_transpose(void) {
    TCase* tc = tcase_create("s21_transpose");
    
    tcase_add_test(tc, test_transpose_example);
    tcase_add_test(tc, test_transpose_square_symmetric);
    tcase_add_test(tc, test_transpose_square_unsymmetric);
    tcase_add_test(tc, test_transpose_row_to_col);
    tcase_add_test(tc, test_transpose_double);
    tcase_add_test(tc, test_transpose_invalid_matrix);
    tcase_add_test(tc, test_transpose_null_result);
    
    return tc;
}

START_TEST(test_determinant_1x1) {
    matrix_t A;
    double result;
    
    s21_create_matrix(1, 1, &A);
    A.matrix[0][0] = 5.5;
    
    int status = s21_determinant(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result, 5.5, 1e-6);
    
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_2x2) {
    matrix_t A;
    double result;
    
    s21_create_matrix(2, 2, &A);
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
    A.matrix[1][0] = 3.0; A.matrix[1][1] = 4.0;
    
    int status = s21_determinant(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result, -2.0, 1e-6);  
    
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_3x3_zero) {
    matrix_t A;
    double result;
    
    s21_create_matrix(3, 3, &A);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0; A.matrix[0][2] = 3.0;
    A.matrix[1][0] = 4.0; A.matrix[1][1] = 5.0; A.matrix[1][2] = 6.0;
    A.matrix[2][0] = 7.0; A.matrix[2][1] = 8.0; A.matrix[2][2] = 9.0;
    
    int status = s21_determinant(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result, 0.0, 1e-6);
    
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_3x3_nonzero) {
    matrix_t A;
    double result;
    
    s21_create_matrix(3, 3, &A);
    
    A.matrix[0][0] = 2.0; A.matrix[0][1] = 1.0; A.matrix[0][2] = 3.0;
    A.matrix[1][0] = 1.0; A.matrix[1][1] = 0.0; A.matrix[1][2] = 2.0;
    A.matrix[2][0] = 3.0; A.matrix[2][1] = 2.0; A.matrix[2][2] = 1.0;
    
    int status = s21_determinant(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result, 3.0, 1e-6);
    
    s21_remove_matrix(&A);
}
END_TEST


START_TEST(test_determinant_identity) {
    matrix_t A;
    double result;
    
    s21_create_matrix(4, 4, &A);
    

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }
    
    int status = s21_determinant(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result, 1.0, 1e-6);
    
    s21_remove_matrix(&A);
}
END_TEST


START_TEST(test_determinant_not_square) {
    matrix_t A;
    double result;
    
    s21_create_matrix(2, 3, &A);
    
    int status = s21_determinant(&A, &result);
    
    ck_assert_int_eq(status, 2);
    
    s21_remove_matrix(&A);
}
END_TEST


START_TEST(test_determinant_invalid_matrix) {
    matrix_t A = {NULL, 0, 0};
    double result;
    
    int status = s21_determinant(&A, &result);
    
    ck_assert_int_eq(status, 1);
}
END_TEST

// Тест 8: NULL указатель на результат (ошибка 1)
START_TEST(test_determinant_null_result) {
    matrix_t A;
    
    s21_create_matrix(2, 2, &A);
    
    int status = s21_determinant(&A, NULL);
    
    ck_assert_int_eq(status, 1);
    
    s21_remove_matrix(&A);
}
END_TEST


START_TEST(test_determinant_4x4) {
    matrix_t A;
    double result;
    
    s21_create_matrix(4, 4, &A);
    
  
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 0.0; A.matrix[0][2] = 2.0; A.matrix[0][3] = -1.0;
    A.matrix[1][0] = 3.0; A.matrix[1][1] = 0.0; A.matrix[1][2] = 0.0; A.matrix[1][3] = 5.0;
    A.matrix[2][0] = 2.0; A.matrix[2][1] = 1.0; A.matrix[2][2] = 4.0; A.matrix[2][3] = -3.0;
    A.matrix[3][0] = 1.0; A.matrix[3][1] = 0.0; A.matrix[3][2] = 5.0; A.matrix[3][3] = 0.0;
    

    int status = s21_determinant(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result, 30.0, 1e-6);
    
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_float) {
    matrix_t A;
    double result;
    
    s21_create_matrix(3, 3, &A);
    
    A.matrix[0][0] = 1.5; A.matrix[0][1] = 2.5; A.matrix[0][2] = 3.5;
    A.matrix[1][0] = 4.5; A.matrix[1][1] = 5.5; A.matrix[1][2] = 6.5;
    A.matrix[2][0] = 7.5; A.matrix[2][1] = 8.5; A.matrix[2][2] = 9.5;
    
    int status = s21_determinant(&A, &result);
    
    ck_assert_int_eq(status, 0);

    ck_assert_double_eq_tol(result, 0.0, 1e-6);
    
    s21_remove_matrix(&A);
}
END_TEST


TCase* tcase_determinant(void) {
    TCase* tc = tcase_create("s21_determinant");
    
    tcase_add_test(tc, test_determinant_1x1);
    tcase_add_test(tc, test_determinant_2x2);
    tcase_add_test(tc, test_determinant_3x3_zero);
    tcase_add_test(tc, test_determinant_3x3_nonzero);
    tcase_add_test(tc, test_determinant_identity);
    tcase_add_test(tc, test_determinant_not_square);
    tcase_add_test(tc, test_determinant_invalid_matrix);
    tcase_add_test(tc, test_determinant_null_result);
    tcase_add_test(tc, test_determinant_4x4);
    tcase_add_test(tc, test_determinant_float);
    
    return tc;
}

START_TEST(test_calc_complements_1x1) {
    matrix_t A, result;
    s21_create_matrix(1, 1, &A);
    A.matrix[0][0] = 5.0;
    
    int status = s21_calc_complements(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_int_eq(result.rows, 1);
    ck_assert_int_eq(result.columns, 1);
    ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_calc_complements_2x2) {
    matrix_t A, result;
    s21_create_matrix(2, 2, &A);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
    A.matrix[1][0] = 3.0; A.matrix[1][1] = 4.0;
    
    int status = s21_calc_complements(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result.matrix[0][0], 4.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], -3.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][0], -2.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 1.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_calc_complements_3x3_example) {
    matrix_t A, result;
    s21_create_matrix(3, 3, &A);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0; A.matrix[0][2] = 3.0;
    A.matrix[1][0] = 0.0; A.matrix[1][1] = 4.0; A.matrix[1][2] = 2.0;
    A.matrix[2][0] = 5.0; A.matrix[2][1] = 2.0; A.matrix[2][2] = 1.0;
    
    int status = s21_calc_complements(&A, &result);
    
    ck_assert_int_eq(status, 0);
    
    ck_assert_double_eq_tol(result.matrix[0][0], 0.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 10.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][2], -20.0, 1e-6);
    
    ck_assert_double_eq_tol(result.matrix[1][0], 4.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], -14.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][2], 8.0, 1e-6);
    
    ck_assert_double_eq_tol(result.matrix[2][0], -8.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[2][1], -2.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[2][2], 4.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_calc_complements_not_square) {
    matrix_t A, result;
    s21_create_matrix(2, 3, &A);
    
    int status = s21_calc_complements(&A, &result);
    
    ck_assert_int_eq(status, 2);
    
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_calc_complements_invalid_matrix) {
    matrix_t A = {NULL, 0, 0}, result;
    
    int status = s21_calc_complements(&A, &result);
    
    ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_calc_complements_null_result) {
    matrix_t A;
    s21_create_matrix(2, 2, &A);
    
    int status = s21_calc_complements(&A, NULL);
    
    ck_assert_int_eq(status, 1);
    
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_calc_complements_identity) {
    matrix_t A, result;
    s21_create_matrix(3, 3, &A);
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }
    
    int status = s21_calc_complements(&A, &result);
    
    ck_assert_int_eq(status, 0);
    
    ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 0.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][2], 0.0, 1e-6);
    
    ck_assert_double_eq_tol(result.matrix[1][0], 0.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 1.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][2], 0.0, 1e-6);
    
    ck_assert_double_eq_tol(result.matrix[2][0], 0.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[2][1], 0.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[2][2], 1.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

TCase* tcase_calc_complements(void) {
    TCase* tc = tcase_create("s21_calc_complements");
    
    tcase_add_test(tc, test_calc_complements_1x1);
    tcase_add_test(tc, test_calc_complements_2x2);
    tcase_add_test(tc, test_calc_complements_3x3_example);
    tcase_add_test(tc, test_calc_complements_not_square);
    tcase_add_test(tc, test_calc_complements_invalid_matrix);
    tcase_add_test(tc, test_calc_complements_null_result);
    tcase_add_test(tc, test_calc_complements_identity);
    
    return tc;
}

START_TEST(test_inverse_matrix_1x1) {
    matrix_t A, result;
    s21_create_matrix(1, 1, &A);
    A.matrix[0][0] = 5.0;
    
    int status = s21_inverse_matrix(&A, &result);
    
    ck_assert_int_eq(status, 0);
    ck_assert_double_eq_tol(result.matrix[0][0], 0.2, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_matrix_2x2) {
    matrix_t A, result;
    s21_create_matrix(2, 2, &A);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
    A.matrix[1][0] = 3.0; A.matrix[1][1] = 4.0;
    
    int status = s21_inverse_matrix(&A, &result);
    
    ck_assert_int_eq(status, 0);
    
    ck_assert_double_eq_tol(result.matrix[0][0], -2.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], 1.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][0], 1.5, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], -0.5, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_matrix_example) {
    matrix_t A, result;
    s21_create_matrix(3, 3, &A);
    
    A.matrix[0][0] = 2.0; A.matrix[0][1] = 5.0; A.matrix[0][2] = 7.0;
    A.matrix[1][0] = 6.0; A.matrix[1][1] = 3.0; A.matrix[1][2] = 4.0;
    A.matrix[2][0] = 5.0; A.matrix[2][1] = -2.0; A.matrix[2][2] = -3.0;
    
    int status = s21_inverse_matrix(&A, &result);
    
    ck_assert_int_eq(status, 0);
    
    ck_assert_double_eq_tol(result.matrix[0][0], 1.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][1], -1.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[0][2], 1.0, 1e-6);
    
    ck_assert_double_eq_tol(result.matrix[1][0], -38.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][1], 41.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[1][2], -34.0, 1e-6);
    
    ck_assert_double_eq_tol(result.matrix[2][0], 27.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[2][1], -29.0, 1e-6);
    ck_assert_double_eq_tol(result.matrix[2][2], 24.0, 1e-6);
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

START_TEST(test_inverse_matrix_singular) {
    matrix_t A, result;
    s21_create_matrix(2, 2, &A);
    
    A.matrix[0][0] = 1.0; A.matrix[0][1] = 2.0;
    A.matrix[1][0] = 2.0; A.matrix[1][1] = 4.0;
    
    int status = s21_inverse_matrix(&A, &result);
    
    ck_assert_int_eq(status, 2);
    
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_not_square) {
    matrix_t A, result;
    s21_create_matrix(2, 3, &A);
    
    int status = s21_inverse_matrix(&A, &result);
    
    ck_assert_int_eq(status, 2);
    
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_matrix_invalid) {
    matrix_t A = {NULL, 0, 0}, result;
    
    int status = s21_inverse_matrix(&A, &result);
    
    ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(test_inverse_matrix_null_result) {
    matrix_t A;
    s21_create_matrix(2, 2, &A);
    
    int status = s21_inverse_matrix(&A, NULL);
    
    ck_assert_int_eq(status, 1);
    
    s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_inverse_identity) {
    matrix_t A, result;
    s21_create_matrix(3, 3, &A);
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }
    
    int status = s21_inverse_matrix(&A, &result);
    
    ck_assert_int_eq(status, 0);
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            double expected = (i == j) ? 1.0 : 0.0;
            ck_assert_double_eq_tol(result.matrix[i][j], expected, 1e-6);
        }
    }
    
    s21_remove_matrix(&A);
    s21_remove_matrix(&result);
}
END_TEST

TCase* tcase_inverse_matrix(void) {
    TCase* tc = tcase_create("s21_inverse_matrix");
    
    tcase_add_test(tc, test_inverse_matrix_1x1);
    tcase_add_test(tc, test_inverse_matrix_2x2);
    tcase_add_test(tc, test_inverse_matrix_example);
    tcase_add_test(tc, test_inverse_matrix_singular);
    tcase_add_test(tc, test_inverse_matrix_not_square);
    tcase_add_test(tc, test_inverse_matrix_invalid);
    tcase_add_test(tc, test_inverse_matrix_null_result);
    tcase_add_test(tc, test_inverse_identity);
    
    return tc;
}

