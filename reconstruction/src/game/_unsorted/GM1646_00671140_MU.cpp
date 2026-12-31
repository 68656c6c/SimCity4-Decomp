#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned int uint;
extern char PTR_FUN_00a80810_00671140;
void RZSTLFree(void *block);
uint FUN_0090fe93_00671140(char*);
template <class T> struct W_prmw_00671140 { T v; W_prmw_00671140() {} W_prmw_00671140(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00671140 &operator=(T x) { v = x; return *this; } };
struct SStr_00671140 { char* b; char* e; char* c; void FUN_004089b0(const SStr_00671140*, int, int, void*); };
struct RS_00671140 { void* vt; SStr_00671140 s; W_prmw_00671140<int> x;
  __forceinline RS_00671140() {}
  RS_00671140(const RS_00671140& o, int a = 0, int n = -1);
  void FUN_0090e869();
  int FUN_0090e4b6();
  __forceinline void Kill() { vt = &PTR_FUN_00a80810_00671140; if (s.b) RZSTLFree(s.b); } };
void FUN_0066fbc0_00671140(RS_00671140, void*, int);
struct Var_00671140 { V64 V16 V16 V4 V1 V1 virtual void v198(void*, int); uint* d; int a, b, c; Var_00671140(); ~Var_00671140(); };
struct Map_00671140 { uint* FUN_0066ecf0(uint*); };
extern Map_00671140 DAT_00b46930_00671140;
struct O {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char* v14(); };
#pragma code_seg(".text$00671140")
void FUN_00671140_00671140(O* p1, char* p2)
{
    uint *d;
    uint id;
    uint *a_26;
    {
        RS_00671140 A;
        A.s.FUN_004089b0((p2 ? (SStr_00671140*)(p2 + 4) : 0), 0, -1, (char*)&id);
        (A.vt) = &PTR_FUN_00a80810_00671140;
        A.x = 0;
        {
            id = FUN_0090fe93_00671140(p1->v14());
            Var_00671140 V;
            RS_00671140 B;
            B.s.FUN_004089b0(&A.s, 0, -1, (char*)&id);
            B.vt = &PTR_FUN_00a80810_00671140;
            W_prmw_00671140<int> *ps_x = &B.x;
            *ps_x = 0;
            B.FUN_0090e869();
            if (B.FUN_0090e4b6() == 0)
            {
                B.Kill();
            }
            else
            {
                {
                    void* buf = operator new(0x10);
                    FUN_0066fbc0_00671140(B, buf, 4);
                    {
                        Var_00671140* pv = &V;
                        pv->v198(buf, 4);
                    }
                    operator delete(buf);
                }
                B.Kill();
                d = V.d;
                uint w0 = d[0], w1 = d[1], w2 = d[2], w3 = d[3];
                {
                    {
                        uint* r = DAT_00b46930_00671140.FUN_0066ecf0(&id);
                        uint c_7;
                        c_7 = w0;
                        r[0] = c_7;
                        r[1] = w2;
                        r[2] = w1;
                        r[3] = w3;
                    }

                }
            }
        }
        if (A.s.b)
        {
            RZSTLFree(A.s.b);
        }
    }
}
#pragma code_seg()


