extern char DAT_00a80810_0044FE70[];
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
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
        char* p = (char*)RZSTLAlloc(8);
        s.b = p; s.e = p; s.c = p + 8;
        *p = 0;
        vt = DAT_00a80810_0044FE70;
        x = 0;
    }
    __forceinline ~AStr_0044FE70() {
        vt = DAT_00a80810_0044FE70;
        if (s.b) RZSTLFree(s.b);
    }
    void assign(const AStr2_0044FE70&);
};
struct AIni_0044FE70 {
    char unknown_0x00[0x3c];
    AIni_0044FE70(const AStr_0044FE70&);
    ~AIni_0044FE70();
    char ReadEntry(const AStr_0044FE70&, const AStr_0044FE70&, AStr_0044FE70&);
};
struct AFS_0044FE70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual const char* GetBase();
    virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual const char* GetDefA();
    virtual const char* GetDefB();
};
struct ASub_0044FE70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void GetIniPath(AStr_0044FE70*);
};
extern "C" AFS_0044FE70* FUN_00913d4e_0044FE70();
extern "C" char FUN_00919e96_0044FE70(const AStr_0044FE70*);
extern "C" char FUN_0091b6ca_0044FE70(const AStr_0044FE70*);
struct AApp_0044FE70 {
    char unknown_0x00[0xc];
    ASub_0044FE70 sub;
    char unknown_0x10[0x50];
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
                        RZSTLFree(t.b);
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
