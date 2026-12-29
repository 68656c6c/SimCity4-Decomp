//@@block 00545D60
#define GVP_(a,b) a##b
#define GVP(a,b) GVP_(a,b)
#define GV1 virtual void GVP(gvslot,__COUNTER__)();
#define GV4 GV1 GV1 GV1 GV1
#define GV16 GV4 GV4 GV4 GV4
#define GV64 GV16 GV16 GV16 GV16
extern "C" double __stdcall sqrt(double);
#pragma intrinsic(sqrt)
struct G3fV_00545D60 { float x, y, z;
  G3fV_00545D60() {}
  G3fV_00545D60(float a, float b, float c) : x(a), y(b), z(c) {}
  G3fV_00545D60(const G3fV_00545D60& o) : x(o.x), y(o.y), z(o.z) {}
  G3fV_00545D60& operator=(const G3fV_00545D60& o) { x = o.x; y = o.y; z = o.z; return *this; }
  G3fV_00545D60 operator+(const G3fV_00545D60& o) const { return G3fV_00545D60(x + o.x, y + o.y, z + o.z); }
  __forceinline float Len() const { return (float)sqrt(x * x + y * y + z * z); }
  __forceinline void SetLen(float L) { float l2 = x * x + y * y + z * z; if (l2 > 0.0f) { float k = L / (float)sqrt(l2); x *= k; y *= k; z *= k; } }
};
struct G3fCM_00545D60 { GV16 GV16 GV4 GV4 GV4 virtual void Adjust(G3fV_00545D60*, G3fV_00545D60*, int); };
struct G3fCity_00545D60 { GV16 GV16 GV4 GV4 virtual G3fCM_00545D60* GetCM(); };
struct G3fPed_00545D60 {
  GV16 virtual void SetPos(G3fV_00545D60*, const G3fV_00545D60*);
  GV4 GV4 GV4 GV1 GV1 virtual bool IsState_00545D60(int);
  GV1 GV1 virtual float GetSpeed_00545D60();
  GV64 GV16 GV4 GV4 GV1 GV1 virtual float GetSpeedMult_00545D60();
  char pad_u1[0x3c]; G3fV_00545D60 pos; char pad_u2[0x20c]; unsigned char f258; char pad_u3[3]; G3fV_00545D60 f25c;
  bool TestCollisionExpensive_00545D60(G3fV_00545D60*, float);
  bool MoveForwardWithCollision(const G3fV_00545D60*, float);
};
extern G3fCity_00545D60* g1003f_city_00545D60;
#pragma code_seg(".text$00545D60")
bool G3fPed_00545D60::MoveForwardWithCollision(const G3fV_00545D60* dir, float dt)
{
    G3fCM_00545D60* cm = g1003f_city_00545D60->GetCM();
    G3fV_00545D60 d = *dir;
    float spd = GetSpeedMult_00545D60();
    spd = GetSpeed_00545D60() * spd * dt;
    d.SetLen(spd);
    G3fV_00545D60 np = d + pos;
    if (!IsState_00545D60(0x20000))
    {
        cm->Adjust(&pos, &np, 0xc49);
    }
    bool hit = TestCollisionExpensive_00545D60(&np, dt);
    if (hit)
    {
        if (f258 && f25c.Len() > 0.0f)
        {
            np.x = np.x + f25c.x;
            np.y = np.y + f25c.y;
            np.z = np.z + f25c.z;
            cm->Adjust(&pos, &np, 0xc49);
            hit = TestCollisionExpensive_00545D60(&np, 0.0);
        }
        if (hit)
        {
            goto done;
        }
    }
    SetPos(&np, dir);
    done:
    f258 = 0;
    return !hit;
}
#pragma code_seg()


