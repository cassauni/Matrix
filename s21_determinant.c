#include "s21_matrix.h"

int s21_determinant(matrix_t *A, double *result) {
  if (s21_is_matrix_valid(A) != OK || result == NULL) {
    return INCORRECT_MATRIX;
  }

  if (A->rows != A->columns) {
    return CALC_ERROR;
  }

  if (A->rows == 1) {
    *result = A->matrix[0][0];
  } else if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  } else {
    double det = 0;
    for (int j = 0; j < A->columns; j++) {
      double minor = s21_minor(A, 0, j);
      det += A->matrix[0][j] * minor * ((j % 2 == 0) ? 1 : -1);
    }
    *result = det;
  }

  return OK;
}