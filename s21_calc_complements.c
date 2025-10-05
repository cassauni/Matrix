#include "s21_matrix.h"

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (s21_is_matrix_valid(A) != OK || result == NULL) {
    return INCORRECT_MATRIX;
  }

  if (A->rows != A->columns) {
    return CALC_ERROR;
  }

  if (s21_create_matrix(A->rows, A->columns, result) != OK) {
    return INCORRECT_MATRIX;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      double minor = 0;
      minor = s21_minor(A, i, j);
      result->matrix[i][j] = minor * ((i + j) % 2 == 0 ? 1 : -1);
    }
  }

  return OK;
}