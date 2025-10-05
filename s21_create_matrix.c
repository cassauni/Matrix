#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int return_code = INCORRECT_MATRIX;

  if (result == NULL) {
    return return_code;
  }

  if (rows > 0 && columns > 0) {
    result->rows = rows;
    result->columns = columns;
    result->matrix = calloc(rows, sizeof(double *));

    if (result->matrix != NULL) {
      int allocation_failed = 0;
      for (int i = 0; i < rows && !allocation_failed; i++) {
        result->matrix[i] = (double *)calloc(columns, sizeof(double));
        if (result->matrix[i] == NULL) {
          allocation_failed = 1;
        }
      }

      if (allocation_failed) {
        for (int i = 0; i < rows; i++) {
          free(result->matrix[i]);
        }
        free(result->matrix);
        result->matrix = NULL;
        return_code = INCORRECT_MATRIX;
      } else {
        return_code = OK;
      }
    }
  }

  return return_code;
}