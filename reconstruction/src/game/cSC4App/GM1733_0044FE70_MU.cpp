//@@block 0044FE70
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern char DAT_00a80810_0044FE70[];
extern "C" void* FUN_0090cf54_0044FE70(unsigned);
extern "C" void FUN_0090cf63_0044FE70(void*);
enum ATag_0044FE70 { ATAG };
struct AStr2_0044FE70 {
    void* vt; char* b; char* e; char* c; int x;
    AStr2_0044FE70(const char*);
};
struct AIn_0044FE70 { char* b; char* e; char* c; void append(char*, char*, char*); };
struct AStr_0044FE70 {
    void* vt; AIn_0044FE70 s; int x;
    AStr_0044FE70();
    AStr_0044FE70(const char*);
    __forceinline AStr_0044FE70(ATag_0044FE70) {
        s.b = 0; s.e = 0; s.c = 0;
        char* p = (char*)FUN_0090cf54_0044FE70(8);
        s.b = p; s.e = p; s.c = p + 8;
        *p = 0;
        vt = DAT_00a80810_0044FE70;
        x = 0;
    }
    __forceinline ~AStr_0044FE70() {
        vt = DAT_00a80810_0044FE70;
        if (s.b) FUN_0090cf63_0044FE70(s.b);
    }
    void assign(const AStr2_0044FE70&);
};
struct AIni_0044FE70 {
    char pad_0xad[0x3c];
    AIni_0044FE70(const AStr_0044FE70&);
    ~AIni_0044FE70();
    char ReadEntry(const AStr_0044FE70&, const AStr_0044FE70&, AStr_0044FE70&);
};
struct AFS_0044FE70 {
    V4
    virtual const char* GetBase();
    V1 V1
    virtual const char* GetDefA();
    virtual const char* GetDefB();
};
struct ASub_0044FE70 {
    V16 V4 V4 V4
    virtual void GetIniPath(AStr_0044FE70*);
};
extern "C" AFS_0044FE70* FUN_00913d4e_0044FE70();
extern "C" char FUN_00919e96_0044FE70(const AStr_0044FE70*);
extern "C" char FUN_0091b6ca_0044FE70(const AStr_0044FE70*);
struct AApp_0044FE70 {
    char pad_0xad[0xc];
    ASub_0044FE70 sub;
    char pad_0xad10[0x50];
    char done; // 60
    void FindAndPossiblyFixIniFiles();
};
#pragma code_seg(".text$0044FE70")
void AApp_0044FE70::FindAndPossiblyFixIniFiles()
{
    if (!done)
    {
        done = 1;
        AFS_0044FE70* fs = FUN_00913d4e_0044FE70();
        if (fs)
        {
            AStr_0044FE70 base(fs->GetBase());
            AStr_0044FE70 path(ATAG);
            char found = 0;
            {
                char junk;
                sub.GetIniPath(&path);
                base.s.append(path.s.b, path.s.e, &junk);
            }
            if (FUN_00919e96_0044FE70(&base))
            {
                {
                    AIni_0044FE70 ini_0044FE70(base);
                    AStr_0044FE70 dir;
                    char ok = ini_0044FE70.ReadEntry(AStr_0044FE70("Directories"), AStr_0044FE70("Data"), dir);
                    if (ok)
                    {
                        found = FUN_0091b6ca_0044FE70(&dir);
                        if (found != 0)
                        {
                            ok = ini_0044FE70.ReadEntry(AStr_0044FE70("Directories"), AStr_0044FE70("PlugIn"), dir);
                            if (ok)
                            {
                                found = FUN_0091b6ca_0044FE70(&dir);
                            }
                        }
                    }
                }
                if (found)
                {
                    goto done_label;
                }
            }
            {
                AStr_0044FE70 s(fs->GetDefA());
                if (FUN_0091b6ca_0044FE70(&s))
                {
                    AStr2_0044FE70 t(fs->GetDefB());
                    s.assign(t);
                    if (t.b)
                    {
                        FUN_0090cf63_0044FE70(t.b);
                    }
                    FUN_0091b6ca_0044FE70(&s);
                }
            }
            done_label:
            ;
        }
    }
}
#pragma code_seg()
