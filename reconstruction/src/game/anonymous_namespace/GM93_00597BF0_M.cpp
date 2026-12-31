#include "cParseError.h"
float __cdecl F67BBA0_93(void *s);
extern char DAT_00aa000c[];
#pragma code_seg(".text$00597BF0")
float __cdecl G93_00597BF0(void *s, float lo, float hi)
{
  float v = F67BBA0_93(s);
  if (v < lo || v > hi) {
  throw nSCRes::cParseError(DAT_00aa000c, (double)lo, (double)hi, (double)v);
  }
  return v;
}
#pragma code_seg()
