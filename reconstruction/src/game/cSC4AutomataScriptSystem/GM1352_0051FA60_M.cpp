#define GV(T,a) (*(T*)(a))
#define FLD(T,p,o) (*(T*)((char*)(p)+(o)))
struct Key845k { unsigned t, g, i; };
struct Res845k { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void Load(void *); };
struct Ini845k { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void GetKeys(unsigned, unsigned *, unsigned *); };
struct Com845k { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Create(unsigned, unsigned, Ini845k **); };
struct Rm845k { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual bool GetResource(Key845k *, unsigned, Res845k **, int, int); };
Com845k *FUN_0090ddf1();
struct __declspec(align(8)) Pair845k { unsigned k; unsigned v; };
struct HM845k { char unknown_0x00[0x10]; int count; void Clear_008eba60(); void Resize_004f0940(int); void Insert_005e04a0(void *, Pair845k *); };
struct Asys845k { bool ImportDriveCommandKeyMap(); };
#pragma code_seg(".text$0051FA60")
bool Asys845k::ImportDriveCommandKeyMap()
{
    HM845k *hm = &FLD(HM845k, this, 0xa4);
    hm->Clear_008eba60();
    Rm845k *rm = GV(Rm845k *, 0xb43ca8);
    Key845k key;
    char ret[12];
    key.t = 0xa2e3d533;
    key.g = 0x6a231eaa;
    key.i = 0x0c0eaad0;
    Res845k *res = 0;
    if (rm->GetResource(&key, 0x42e3ea4b, &res, 0, 0)) {
        Ini845k *ini = 0;
        Com845k *com = FUN_0090ddf1();
        if (ini) {
            Ini845k *t = ini;
            ini = 0;
            t->Release();
        }
        if (com->Create(0x42e967be, 0xe2c1b3c4, &ini)) {
            res->Load(ini);
            for (unsigned i = 0; i < 13; i++) {
                unsigned keys[8];
                unsigned n = 8;
                ini->GetKeys(i, keys, &n);
                unsigned j = 0;
                if (j < n) {
                    Pair845k pr;
                    pr.v = i;
                    do {
                        pr.k = keys[j];
                        hm->Resize_004f0940(hm->count + 1);
                        hm->Insert_005e04a0(ret, &pr);
                        j++;
                    } while (j < n);
                }
            }
        }
        if (ini)
            ini->Release();
    }
    if (res)
        res->Release();
    return true;
}
#pragma code_seg()











