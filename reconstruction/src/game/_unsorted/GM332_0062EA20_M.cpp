 typedef unsigned short wchar_t;
#define true 1
#define false 0
void FUN_0062dbd0(float *first, int hole, int top, int a, int b);
#pragma code_seg(".text$0062EA20")
void FUN_0062ea20(float *first, int hole, int len, int a, int b)
{
  int top = hole;
  int child = hole * 2 + 2;
  while (child < len) {
    if (first[child] < first[child - 1]) child--;
    first[hole] = first[child];
    hole = child;
    child = child * 2 + 2;
  }
  if (child == len) {
    first[hole] = first[child - 1];
    hole = child - 1;
  }
  FUN_0062dbd0(first, hole, top, a, b);
}
#pragma code_seg()
