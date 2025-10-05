#include "s21_matrix.h"

double s21_minor(matrix_t *A, int row, int col) {
  matrix_t minor_matrix;
  s21_create_matrix(A->rows - 1, A->columns - 1, &minor_matrix);

  int minor_i = 0, minor_j = 0;
  for (int i = 0; i < A->rows; i++) {
    if (i != row) {
      minor_j = 0;
      for (int j = 0; j < A->columns; j++) {
        if (j != col) {
          minor_matrix.matrix[minor_i][minor_j] = A->matrix[i][j];
          minor_j++;
        }
      }
      minor_i++;
    }
  }

  double minor_determinant = 0;
  s21_determinant(&minor_matrix, &minor_determinant);
  s21_remove_matrix(&minor_matrix);

  return minor_determinant;
}