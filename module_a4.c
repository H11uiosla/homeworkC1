#include "module_a4.h"

void merge_arrays(const int *even, int even_len, const int *odd,  int odd_len, int *merged, int *merged_len) {
  int pos = 0;

  for (int i = 0; i < even_len; i++) {
    merged[pos++] = even[i];
  }
  for (int i = 0; i < odd_len; i++) {
    merged[pos++] = odd[i];
  }
  *merged_len = pos;
}
