unsigned int *  FUN_007d03a0(unsigned int *arg1, int arg2, unsigned int *arg3);

#pragma code_seg(".text$007D03A0")
struct Sub_007D03A0 { void Asg(unsigned a, unsigned b, void *c); };
unsigned int *  FUN_007d03a0(unsigned int *arg1, int arg2, unsigned int *arg3)
{
  char *p1 = (char *)arg1;
  int i1 = ((char *)arg2 - p1) / 0x18;
  if (0 < i1) {
    char *dst = (char *)arg3;
    char *q4 = (char *)arg3 + 8;
    int n = i1;
    do {
      *(unsigned *)dst = *(unsigned *)p1;
      unsigned *src = (p1 != (char *)-4) ? (unsigned *)(p1 + 8) : (unsigned *)0;
      if ((char *)src != q4)
        ((Sub_007D03A0 *)q4)->Asg(src[0], src[1], &arg3);
      p1 += 0x18; dst += 0x18; q4 += 0x18;
    } while (--n != 0);
    return (unsigned int *)dst;
  }
  return arg3;
}
#pragma code_seg()





