#ifndef TCASES_H
#define TCASES_H

#include <check.h>
#include <stdlib.h>
#include <math.h>

#include "../s21_matrix.h"


TCase* tcase_create_matrix(void);
TCase* tcase_eq_matrix(void);
TCase* tcase_remove_matrix(void);
TCase* tcase_sum_matrix(void);
TCase* tcase_sub_matrix(void);

#endif  