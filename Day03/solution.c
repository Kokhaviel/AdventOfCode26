#include <stdlib.h>
#include <stdio.h>

// Length of the first line = size of the grid
static int first_line_length(FILE *f) {
  int length = 0;
  int ch;
  while ((ch = fgetc(f)) != '\n' && ch != EOF) {
    length++;
  }
  rewind(f);
  return length;
}

int main(void) {
  int status = EXIT_FAILURE;


  FILE *input_file = fopen("input", "r");
  if (input_file == NULL) {
    puts("Unable to open file");
    return EXIT_FAILURE;
  }

  int size = first_line_length(input_file);
  if (size == 0) goto cleanup;

  char **grid = malloc(size * sizeof *grid);
  if (grid == NULL) goto cleanup;

  for (int i = 0; i < size; i++) {
    grid[i] = malloc(size * sizeof *grid[i]);
    if (grid[i] == NULL) {
      for (int j = i-1; j >= 0; j--) free(grid[j]);
      goto cleanup;
    }
  }

  int ch;
  int row = 0;
  int col = 0;
  while ((ch = fgetc(input_file)) != EOF) {
    if (ch == '\n') {
      col = 0; row++;
      continue;
    }
    grid[row][col] = (ch == '#' ? 1 : 0);
    col++;
  }

  int nb_squares = 0;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (!grid[i][j]) continue;

      // Part 1
      for (int k = 1; i+k < size && j+k < size; k++) {
        if (grid[i][j+k] && grid[i+k][j] && grid[i+k][j+k]) nb_squares++;
      }

      // Part 2
      for (int k = 1; i+k < size && j+k < size; ++k) {
        for (int l = 1; l <= i && j+l+k < size; ++l) {
          if (grid[i+k][j+l] && grid[i+k-l][j+l+k] && grid[i-l][j+k]) nb_squares++;
        }
      }

    }
  }

  printf("Number of squares : %d\n", nb_squares);

  status = EXIT_SUCCESS;
  for(int i = 0; i < size; i++) {
    free(grid[i]);
  }
cleanup:
  free(grid);
  fclose(input_file);
  return status;
}
