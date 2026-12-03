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

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

char *pattern = "roygbv";

int count_travel(char sequence[], int seq_length, int *prec) {
  int i = 0;
  char ch;
  char *pattern_location;
  int diff;
  int distance;
  int sequence_walk = 0;
  while (i < seq_length && (ch = sequence[i]) != '\n') {
    pattern_location = strchr(pattern, ch);
    diff = pattern_location - pattern;
    distance = (diff - *prec + strlen(pattern)) % strlen(pattern);
    if (distance == 0) distance = strlen(pattern);
    sequence_walk += distance;
    *prec = diff;
    i++;
  }

  return sequence_walk;
}

int main(void) {
  int status = EXIT_FAILURE;


  FILE *input_file = fopen("input", "r");
  if (input_file == NULL) {
    puts("Unable to open file");
    return EXIT_FAILURE;
  }

  int prec = 0;
  char buf[8];
  int total_walk = 0;
  while(fgets(buf, sizeof buf, input_file)) {
     total_walk += count_travel(buf, strlen(buf), &prec);
  }
  rewind(input_file);


  printf("Total walk : %d\n", total_walk);

  rewind(input_file);
  int count[strlen(pattern)];
  for (int i = 0; i < strlen(pattern); i++) count[i] = 0;

  int ch;
  char *pattern_location;
  int diff;
  int total_sequence_len = 0;
  prec = 0;
  total_walk = 0;
  while ((ch = fgetc(input_file)) != EOF) {
    if (ch == '\n') continue;
    pattern_location = strchr(pattern, ch);
    diff = pattern_location - pattern;

    count[diff]++;
    total_sequence_len++;
  }

  char rearranged[total_sequence_len];
  int position = 0;
  int next_color_id;
  for (int i = 0; i < strlen(pattern); i++) {
    next_color_id = (strlen(pattern)-i)%strlen(pattern); 
    for (int j = position; j < position + count[next_color_id]; j++) {
      rearranged[j] = pattern[next_color_id];
    }
    position += count[next_color_id];
  }

  prec = 0;
  total_walk = count_travel(rearranged, total_sequence_len, &prec);

  printf("Total walk : %d\n", total_walk);

  status = EXIT_SUCCESS;

cleanup:
  fclose(input_file);

  return status;
}
