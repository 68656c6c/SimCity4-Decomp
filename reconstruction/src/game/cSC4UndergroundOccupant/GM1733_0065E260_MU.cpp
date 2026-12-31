#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
int FUN_006240d0_0065E260(int, int, int, void *, int);
struct WallVec800_0065E260 { int b, e, c; void Er_0065E260(int f, int l, char *q) { e = FUN_006240d0_0065E260(l, e, f, q, 0); } void Clr(char *q) { Er_0065E260(b, e, q); } };
struct Rel800_0065E260 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void s2(); };
int FUN_006240d0_0065E260(int, int, int, void *, int);
char FUN_006585e0_0065E260(int, int, int, Rel800_0065E260 **);
struct cSC4UndergroundOccupant_0065E260 {
    V16 V16 V4 V4 V4 V1 V1 V1 virtual char s47_0065E260(int, int);
    V16 V16 V1 V1 virtual int s82_0065E260();
    V4 V1 virtual void s88_0065E260();
    V4 V4 V1 V1 V1 virtual void s100_0065E260(int);
    V1 virtual int s102_0065E260();
    char unknown_0x04[0x178];
    int n;
    WallVec800_0065E260 v[4];
    char unknown_0x1b0[0x8c];
    int a23c;
    int a240;
    char unknown_0x244[4];
    char f248, f249, f24a;
    void AddWallQuad_0065E260(int, int, WallVec800_0065E260 *);
    char IsImaginaryConnection_0065E260(int);
    void CreateWalls(char p);
};
#pragma code_seg(".text$0065E260")
void cSC4UndergroundOccupant_0065E260::CreateWalls(char p)
{
    for (int k = 0; k < 4; k++)
        v[k].Clr(&p);
    s88_0065E260();
    n = 0;
    char fl[4];
    fl[0] = 1; fl[1] = 1; fl[2] = 1; fl[3] = 1;
    Rel800_0065E260 *rel = 0;
    if (FUN_006585e0_0065E260(a23c, a240, s82_0065E260(), &rel)) {
        rel->s2();
    } else {
        char a = f249;
        if ((char)(f24a ^ a)) {
            int hi, lo;
            if (f248) {
                hi = 1;
                lo = 3;
                if (a) { fl[2] = 0; fl[3] = 0; }
                else { fl[0] = 0; fl[1] = 0; }
            } else {
                hi = 0;
                lo = 2;
                if (a) { fl[1] = 0; fl[2] = 0; }
                else { fl[0] = 0; fl[3] = 0; }
            }
            AddWallQuad_0065E260(hi, lo, (WallVec800_0065E260 *)this + (n + 0x20));
            n++;
        }
    }
    int pr[4][2];
    pr[0][0] = 1; pr[0][1] = 0;
    pr[1][0] = 0; pr[1][1] = 3;
    pr[2][0] = 3; pr[2][1] = 2;
    pr[3][0] = 2; pr[3][1] = 1;
    for (int i = 0; i < 4; i++) {
        if (fl[i]) {
            if (!s47_0065E260(i, s102_0065E260()) || IsImaginaryConnection_0065E260(i)) {
                AddWallQuad_0065E260(pr[i][0], pr[i][1], (WallVec800_0065E260 *)this + (n + 0x20));
                n++;
            }
        }
    }
    if (p) s100_0065E260(1);
}
#pragma code_seg()






