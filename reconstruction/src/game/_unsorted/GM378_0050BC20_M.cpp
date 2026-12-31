void *RZSTLAlloc(unsigned size);
#pragma code_seg(".text$0050BC20")
int *__stdcall FUN_0050bc20(int n, int *first, int *last) {
  int *r = n ? (int *)RZSTLAlloc(n << 2) : 0;
  int c = last - first;
  int *d = r;
  if (c > 0) {
    int *s = first;
    do {
      *d = *s;
      ++s;
      ++d;
    } while (--c);
  }
  return r;
}
#pragma code_seg()

