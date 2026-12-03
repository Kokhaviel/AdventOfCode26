/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 * If it is not possible or desirable to put the notice in a particular
 * file, then You may include the notice in a location (such as a
 * LICENSE file in a relevant directory) where a recipient would be
 * likely to look for such a notice.
 *
 * Copyright (c) 2026 Adrien Golinelli
 */

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

struct list_cell {
  int value;
  int freq;
  struct list_cell *next;
};

typedef struct list_cell *cells_array[3];

int save_value(struct list_cell *first_cell, int value) {
  struct list_cell *current = first_cell;
  struct list_cell *previous = NULL;
  while (current != NULL && current->value != value) {
    previous = current;
    current = current->next;
  }

  if(current == NULL) {
    previous->next = malloc(sizeof(struct list_cell));
    if (previous->next == NULL) {
      puts("Allocation error");
      return 1;
    }
    *previous->next = (struct list_cell){.value = value, .freq = 1, .next = NULL};
  } else {
    current->freq++;
  }

  return 0;
}

void most_common_cells(struct list_cell *first_cell, cells_array most_common) {
  struct list_cell *current = first_cell;

  while (current != NULL) {
    if (current->freq != 0) {
      for(int i = 0; i < 3; i++) {
        if (most_common[i] == NULL || most_common[i]->freq <= current->freq) {
          for (int j = 2; j > i; j--) {
            most_common[j] = most_common[j-1];
          }
          most_common[i] = current;
          break;
        }
      }
    }

    current = current->next;
  }
}

void less_common_cells(struct list_cell *first_cell, cells_array less_common) {
  struct list_cell *current = first_cell;

  while (current != NULL) {
    if (current->freq != 0) {
      for(int i = 0; i < 3; i++) {
        if (less_common[i] == NULL || less_common[i]->freq >= current->freq) {
          for (int j = 2; j > i; j--) {
            less_common[j] = less_common[j-1];
          }
          less_common[i] = current;
          break;
        }
      }
    }

    current = current->next;
  }
}


void print_list(struct list_cell *first_cell) {
  struct list_cell *current = first_cell;
  while (current != NULL) {
    printf("[value: %d, freq: %d]\n", current->value, current->freq);
    current = current->next;
  }
}

int main(void) {

  int status = EXIT_FAILURE;

  FILE *input_file = fopen("input", "r");
  if (input_file == NULL) {
    puts("Unable to open file");
    return EXIT_FAILURE;
  }
  struct list_cell values_list = {.value = 0, .freq = 0, .next = NULL};
  char buf[8];

  while (fgets(buf, sizeof buf, input_file)) {
    if (save_value(&values_list, atoi(buf))) {
      goto cleanup;
    }
  }

  cells_array most_common = {NULL};
  most_common_cells(&values_list, most_common);
  if (most_common[0] == NULL || most_common[1] == NULL || most_common[2] == NULL) {
    puts("Not enough values");
    goto cleanup;
  }
  intmax_t most_common_product = (intmax_t)most_common[0]->value*most_common[1]->value*most_common[2]->value;
  printf("Most common : %" PRIdMAX "\n", most_common_product);

  cells_array less_common = {NULL};
  less_common_cells(&values_list, less_common);
  if (less_common[0] == NULL || less_common[1] == NULL || less_common[2] == NULL) {
    puts("Not enough values");
    goto cleanup;
  }
  intmax_t less_common_product = (intmax_t)less_common[0]->value*less_common[1]->value*less_common[2]->value;
  printf("Less common : %" PRIdMAX "\n", less_common_product);

  status = EXIT_SUCCESS;
cleanup:
  while (values_list.next != NULL) {
    struct list_cell *next = values_list.next->next;
    free(values_list.next);
    values_list.next = next;
  }

  fclose(input_file);
  return status;
}

/*
 * Correctness and robustness issues:
 *
 * - save_value() assumes first_cell is a valid cell. The current usage provides
 *   a sentinel, but without one, an empty list leaves previous == NULL and
 *   previous->next dereferences NULL.
 * - atoi() cannot detect invalid input or report integer overflow. Will work with AOC inputs.
 * - buf[8] assumes each input line contains at most 7 characters. 
 * - freq++ can overflow. This is unlikely with AOC inputs
 */
