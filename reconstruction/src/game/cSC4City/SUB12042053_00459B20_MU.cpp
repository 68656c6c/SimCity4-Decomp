class cIGZString;
struct CKey_00459B20 { unsigned type, group, inst; };
struct CKeyC_00459B20 { unsigned type, group, inst; CKeyC_00459B20(unsigned t, unsigned g, unsigned i) : type(t), group(g), inst(i) {} };
struct IDB_00459B20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual int GetSize(void *k);
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual int Read(void *k, void *buf, int *size); };
struct IProps_00459B20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual bool Load(void *k, void *buf, int size); };
bool FileExists(const cIGZString &);
IDB_00459B20 *OpenDB_00459B20(const cIGZString &, int, int);
void CloseDB_00459B20(IDB_00459B20 *);
bool LoadDefaultA_00459B20(IProps_00459B20 *);
void LoadDefaultB_00459B20(IProps_00459B20 *);
void *NewArr_00459B20(unsigned);
void DelArr_00459B20(void *);
struct CityX_00459B20 {
    char pad_u1[0x204]; bool loaded;
    void WriteRegionViewThumbnail(IProps_00459B20 *dst, const cIGZString &path, bool reset);
};
#pragma code_seg(".text$00459B20")
void CityX_00459B20::WriteRegionViewThumbnail(IProps_00459B20 *dst, const cIGZString &path, bool reset)
{
    bool ok = false;
    if (reset)
        loaded = false;
    if (!loaded && FileExists(path)) {
        IDB_00459B20 *db = OpenDB_00459B20(path, 0, 1);
        if (db) {
            CKey_00459B20 k1 = { 0x8a2482b9, 0x4a2482bb, 0 };
            int size = db->GetSize(&k1);
            if (size != -1) {
                void *buf = NewArr_00459B20(size);
                if (db->Read(&k1, buf, &size) && dst->Load(&k1, buf, size))
                    ok = true;
                DelArr_00459B20(buf);
                if (ok) {
                    CKey_00459B20 k2 = { 0x2026960b, 0x4a2482bb, 1 };
                    size = db->GetSize(&k2);
                    if (size != -1) {
                        buf = NewArr_00459B20(size);
                        if (db->Read(&k2, buf, &size))
                            dst->Load(&k2, buf, size);
                        DelArr_00459B20(buf);
                    }
                    CKey_00459B20 k3 = { 0x8a2482b9, 0x4a2482bb, 2 };
                    size = db->GetSize(&k3);
                    if (size != -1) {
                        buf = NewArr_00459B20(size);
                        if (db->Read(&k3, buf, &size))
                            dst->Load(&k3, buf, size);
                        DelArr_00459B20(buf);
                    }
                    CKey_00459B20 k4 = { 0x2026960b, 0x4a2482bb, 3 };
                    size = db->GetSize(&k4);
                    if (size != -1) {
                        buf = NewArr_00459B20(size);
                        if (db->Read(&k4, buf, &size))
                            dst->Load(&k4, buf, size);
                        DelArr_00459B20(buf);
                    }
                }
            }
            CloseDB_00459B20(db);
            if (ok)
                goto done;
        }
    }
    if (!LoadDefaultA_00459B20(dst))
        LoadDefaultB_00459B20(dst);
done:
    loaded = true;
}
#pragma code_seg()
