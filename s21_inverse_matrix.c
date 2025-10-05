#include "s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int return_code = 0;

  if (s21_is_matrix_valid(A) != OK || result == NULL) {
    return_code = 1;
  } else if (A->rows != A->columns) {
    return_code = 2;
  } else {
    double det = 0;
    if (s21_determinant(A, &det) != 0 || fabs(det) < 1e-6) {
      return_code = (fabs(det) < 1e-6) ? 2 : 1;
    } else {
      matrix_t complements = {0};
      if (s21_calc_complements(A, &complements) != 0) {
        return_code = 1;
      } else {
        matrix_t transposed_complements = {0};
        if (s21_transpose(&complements, &transposed_complements) != 0) {
          s21_remove_matrix(&complements);
          return_code = 1;
        } else {
          if (s21_create_matrix(A->rows, A->columns, result) != 0) {
            s21_remove_matrix(&complements);
            s21_remove_matrix(&transposed_complements);
            return_code = 1;
          } else {
            for (int i = 0; i < A->rows; i++) {
              for (int j = 0; j < A->columns; j++) {
                result->matrix[i][j] =
                    transposed_complements.matrix[i][j] / det;
              }
            }
          }
          s21_remove_matrix(&complements);
          s21_remove_matrix(&transposed_complements);
        }
      }
    }
  }

  return return_code;
}