//@@block 00614E50
typedef unsigned bool undefined;
extern undefined DAT_00b62698;

struct G1266L_00614E50 { virtual void vfn_0x0(); virtual void Lock(); virtual void Unlock(); };
struct G1266P_00614E50 { void *Alloc_5B9FC0(int n); };
extern G1266P_00614E50 DAT_00b626a0;
void *__cdecl G1266_copy_5F51B0(void *first, void *last, void *d, void *tag);
void *__stdcall G1266_00614E50(int n, void *first, void *last);
#pragma code_seg(".text$00614E50")
void *__stdcall G1266_00614E50(int n, void *first, void *last)
{
    ((G1266L_00614E50*)&DAT_00b62698)->Lock();
    void *r = DAT_00b626a0.Alloc_5B9FC0(n * 0x14);
    ((G1266L_00614E50*)&DAT_00b62698)->Unlock();
    G1266_copy_5F51B0(first, last, r, &n);
    return r;
}
#pragma code_seg()







