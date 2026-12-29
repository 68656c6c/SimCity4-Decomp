//@@block 00653130
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V2 V1 V1
#define V3 V1 V1 V1
#define V4 V1 V1 V1 V1
#define V8 V4 V4
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Vtx7_00653130 { int a0; float y; int a2, a3, a4, a5; };
struct Self7_00653130 {
  V16 V8
  virtual char Rot_00653130();
  V64 V8 V2
  virtual int Mode(char*);
  char p4[0xf8];
  unsigned fmt;
  char p100[0xb4];
  Vtx7_00653130* src;
  char p1b8[0x2c];
  Vtx7_00653130* vb;
  Vtx7_00653130* ve;
  char p1ec[0x270 - 0x1ec];
  Vtx7_00653130 quad[4];
  void F();
  __forceinline void Reset() {
    for (unsigned char i = 0; i < 4; i++)
      quad[i] = src[i];
  }
};
#pragma code_seg(".text$00653130")
void Self7_00653130::F()
{
    if (fmt != 0x300 && fmt != 0x4b00)
    {
        Reset();
        return;
    }
    char tmp;
    if (Mode(&tmp))
    {
        if ((unsigned)(ve - vb) >= 8)
        {
            int rot = (unsigned char)(4 - Rot_00653130());
            quad[rot % 4] = vb[4];
            quad[(rot + 1) % 4] = vb[5];
            quad[(rot + 2) % 4] = vb[7];
            quad[(rot + 3) % 4] = vb[6];
            return;
        }
    }
    else
    {
        if ((unsigned)(ve - vb) >= 8)
        {
            int rot = (unsigned char)(4 - Rot_00653130());
            int i0 = rot % 4;
            quad[i0] = vb[4];
            int i1 = (rot + 1) % 4;
            quad[i1] = vb[5];
            int i2 = (rot + 2) % 4;
            quad[i2] = vb[7];
            int i3 = (rot + 3) % 4;
            quad[i3] = vb[6];
            quad[i0].y -= (vb[4].y - vb[0].y) * 2.0f;
            quad[i1].y -= (vb[5].y - vb[1].y) * 2.0f;
            quad[i2].y -= (vb[7].y - vb[11].y) * 2.0f;
            quad[i3].y -= (vb[6].y - vb[10].y) * 2.0f;
            return;
        }
    }
    Reset();
}
#pragma code_seg()
// submitted: noratheexplora
// fixes-bug: best draft (volatile) returned before copying the four quad vertices in the Mode() branch and placed the fmt check/Reset after the branches (Reset left dead); clean rewrite: fmt check first, Mode branches, Reset fallback
// improves: 00653130

// submitted: ploppable-llama; model claude-opus-5-5
