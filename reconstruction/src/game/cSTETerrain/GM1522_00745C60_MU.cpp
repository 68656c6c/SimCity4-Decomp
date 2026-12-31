






















































#pragma code_seg(".text$00745C60")
struct Ref745C60_00745C60 { char unknown_0x00[0x28]; unsigned char lvl; };
struct Arg745C60_00745C60 { char unknown_0x00[0x14]; unsigned char cur; char unknown_0x15[3]; float scale; char unknown_0x1c[4]; Ref745C60_00745C60 *ref; };
struct Ter745C60_00745C60 {
  void Raise_00744ca0_00745C60(int v, float d);
  void Rec_00744af0_00745C60(int v, float d);
  bool F_00745c60(int v, Arg745C60_00745C60 *a);
};
bool Ter745C60_00745C60::F_00745c60(int v, Arg745C60_00745C60 *a)
{
  unsigned char t = a->ref->lvl;
  unsigned char c = a->cur;
  if (c == t) return false;
  if (c > t) {
    Raise_00744ca0_00745C60(v, (float)(int)(c - t) * a->scale);
    return true;
  }
  Rec_00744af0_00745C60(v, (float)(int)(t - c) * a->scale);
  return true;
}
#pragma code_seg()



































































