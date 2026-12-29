//@@block 0058BC70
typedef unsigned int u32;
#define P(p,o) (*(u32*)((char*)(p)+(o)))
void* FUN_0090cf54(u32);
u32 FUN_00588b10(u32,u32,u32,void*);
void FUN_00589e00(u32,u32,u32,void*,int);
void FUN_0058a4c0(u32,u32,u32,void*,int);

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

struct G58 { int v[1]; void F58BAE0(int,int,int); void F58BC70(int,int,int,int); void F58BF30(char*,u32); void F58BFF0(char*,int); };

#pragma code_seg()

struct G929_C58 { void Clr_5db590(); };
inline const u32& G929_Max58(const u32& a, const u32& b) { return a < b ? b : a; }
#pragma code_seg(".text$0058BC70")
void G58::F58BC70(int p2, int p3, int p4, int p5)
{
    u32 old;
    if (p3 != p4)
    {
        int *t = (int*)this;
        u32 n = (p4 - p3) / 0x14;
        if ((u32)((t[2] - t[1]) / 0x14) >= n)
        {
            u32 after = (t[1] - p2) / 0x14;
            int oldf = *(int volatile*)&t[1];
            if (after > n)
            {
                int src = oldf - n * 0x14;
                FUN_00588b10(src, oldf, oldf, &p3);
                t[1] = t[1] + n * 0x14;
                FUN_00589e00(p2, src, oldf, &p3, 0);
                FUN_0058a4c0(p3, p4, p2, &p3, 0);
            }
            else
            {
                int mid = p3 + after * 0x14;
                FUN_00588b10(mid, p4, oldf, &p3);
                t[1] = t[1] + (n - after) * 0x14;
                FUN_00588b10(p2, oldf, t[1], &p3);
                t[1] = t[1] + after * 0x14;
                void* a_26 = &p3;
                FUN_0058a4c0(p3, mid, p2, a_26, 0);
            }
        }
        else
        {
            old = (t[1] - t[0]) / 0x14;
            u32 len = old + G929_Max58(old, n);
            int ns = len ? (int)FUN_0090cf54(len * 0x14) : 0;
            u32 nf = FUN_00588b10(t[0], p2, ns, &p3);
            nf = FUN_00588b10(p3, p4, nf, &p3);
            nf = FUN_00588b10(p2, t[1], nf, &p3);
            ((G929_C58*)this)->Clr_5db590();
            t[1] = nf;
            t[0] = ns;
            t[2] = ns + len * 0x14;
        }
    }
}





#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()




#pragma code_seg()
#pragma code_seg()



