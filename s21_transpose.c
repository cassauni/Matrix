#include "s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *result) {
  int return_code = OK;

  if (s21_is_matrix_valid(A) != OK || result == NULL) {
    return_code = INCORRECT_MATRIX;
  } else {
    if (s21_create_matrix(A->columns, A->rows, result) != OK) {
      return_code = INCORRECT_MATRIX;
    } else {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[j][i] = A->matrix[i][j];
        }
      }
    }
  }

  return return_code;
}