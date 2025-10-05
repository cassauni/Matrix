#include "s21_matrix.h"

int s21_matrices_compatible(matrix_t *A, matrix_t *B) {
  return (A->rows == B->rows && A->columns == B->columns) ? OK : CALC_ERROR;
}