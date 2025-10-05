#include "s21_matrix.h"

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int return_code = OK;

  if (s21_is_matrix_valid(A) != OK || s21_is_matrix_valid(B) != OK ||
      result == NULL) {
    return_code = INCORRECT_MATRIX;
  } else if (s21_matrices_compatible(A, B) != OK) {
    return_code = CALC_ERROR;
  } else {
    if (s21_create_matrix(A->rows, A->columns, result) != OK) {
      return_code = INCORRECT_MATRIX;
    } else {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
        }
      }
    }
  }

  return return_code;
}