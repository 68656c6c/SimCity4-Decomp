// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_00583190 { T v; W_prmw_00583190() {} W_prmw_00583190(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00583190 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
//@@block 00583190
extern int DAT_00b22c08_00583190;
struct Vec3_00583190 {
  W_prmw_00583190<float> x, y, z;
  __forceinline Vec3_00583190() { *(int*)&x = DAT_00b22c08_00583190; *(int*)&y = DAT_00b22c08_00583190; *(int*)&z = DAT_00b22c08_00583190; }
};
struct Mat3_00583190 {
  Vec3_00583190 r[3];
  __forceinline Mat3_00583190() {}
  __forceinline void SetIdentity() {
    r[1].x = 0; r[2].x = 0; r[0].x = 1.0f;
    r[0].y = 0; r[1].y = 1.0f; r[2].y = 0;
    r[0].z = 0; r[1].z = 0; r[2].z = 1.0f;
  }
};
struct Xf_00583190 {
  bool b0_00583190, b1_00583190;
  Mat3_00583190 m;
  Vec3_00583190 t;
  W_prmw_00583190<float> s;
  __forceinline Xf_00583190() : b0_00583190(false), b1_00583190(false) { SetIdentity(); }
  __forceinline void SetIdentity() { m.SetIdentity(); s = 1.0f; t.x = 0; t.y = 0; t.z = 0; b1_00583190 = false; b0_00583190 = false; }
};
struct Vec3P_00583190 {
  W_prmw_00583190<float> x, y, z;
  __forceinline Vec3P_00583190() { *(int*)&x = DAT_00b22c08_00583190; *(int*)&y = DAT_00b22c08_00583190; *(int*)&z = DAT_00b22c08_00583190; }
};
struct Mat3P_00583190 {
  Vec3P_00583190 r[3];
  __forceinline Mat3P_00583190() {}
  __forceinline void SetIdentity() {
    r[1].x = 0; r[2].x = 0; r[0].x = 1.0f;
    r[0].y = 0; r[2].y = 0; r[1].y = 1.0f;
    r[0].z = 0; r[1].z = 0; r[2].z = 1.0f;
  }
};
struct XfP_00583190 {
  bool b0_00583190, b1_00583190;
  Mat3P_00583190 m;
  Vec3P_00583190 t;
  W_prmw_00583190<float> s;
  __forceinline XfP_00583190() : b0_00583190(false), b1_00583190(false) { SetIdentity(); }
  __forceinline void SetIdentity() { m.SetIdentity(); s = 1.0f; t.x = 0; t.y = 0; t.z = 0; b1_00583190 = false; b0_00583190 = false; }
};
struct cSC4DecalDescription_00583190 { int d[0x19]; cSC4DecalDescription_00583190(); };
struct cSC4DecalEffect_00583190 {
  virtual void f();
  int m4_00583190;
  bool b8_00583190;
  cSC4DecalDescription_00583190 desc;
  int m70_00583190;
  Xf_00583190 x1;
  XfP_00583190 x2;
  int e4, e8;
  float ec;
  int f0;
  float f4[7];
  bool b110;
  int m114;
  W_prmw_00583190<float> m118;
  int m11c; W_prmw_00583190<int> m120;
  cSC4DecalEffect_00583190();
};
#pragma code_seg(".text$00583190")
cSC4DecalEffect_00583190::cSC4DecalEffect_00583190() : m4_00583190(0), b8_00583190(false), m70_00583190(-1)
{
    e4 = 0;
    e8 = 0;
    f0 = 0;
    b110 = false;
    ec = 1.0f;
    f4[0] = 1.0f;
    f4[1] = 1.0f;
    f4[2] = 1.0f;
    f4[3] = 1.0f;
    f4[4] = 1.0f;
    f4[5] = 1.0f;
    f4[6] = 1.0f;
    m118 = 1.0f;
    m11c = 0;
    m120 = 0;
}
#pragma code_seg()
