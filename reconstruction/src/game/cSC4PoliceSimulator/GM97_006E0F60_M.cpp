typedef unsigned int u32;
struct G97B_Mid_006E0F60 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual bool Get(u32 id, float *out); };
struct G97B_006E0F60 { char unknown_0x00[8]; G97B_Mid_006E0F60 m; float R(u32 id); };
#pragma code_seg(".text$006E0F60")
extern const float G97B_f;
float G97B_006E0F60::R(u32 id)
{
 float r[6];
 if (m.Get(id, r)) return r[2];
 return G97B_f;
}
#pragma code_seg()
