//@@block 00589E00
#include <string>























































#pragma code_seg(".text$00589E00")
struct P8_00589E00 { int c, d; };
struct S14_00589E00 { std::string s; P8_00589E00 p; };
S14_00589E00 *CopyBackward_00589E00(S14_00589E00 *first, S14_00589E00 *last, S14_00589E00 *result,
                                    const std::random_access_iterator_tag &, int *)
{
  for (int n = last - first; n > 0; --n)
    *--result = *--last;
  return result;
}














