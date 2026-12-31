#include <hash_map>
#include <string>
#include "cRZString.h"
typedef unsigned int uint;

struct CityT_004A7200 {
    virtual void vfn_0x00(); virtual void vfn_0x04();
    virtual void Release();
    virtual void vfn_0x0c();
    virtual void f10();
    virtual void vfn_0x14();
    virtual void f18(int a, int b, int c);
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual uint Id();
    virtual void SetId(uint id);
    virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void f7c(cRZString* s);
    virtual void vfn_0x80();
    virtual void f84(cRZString* s);
};
struct Entry_004A7200 { CityT_004A7200* city; };
struct CityKey_004A7200 { uint x, z; };
struct CityKeyHash_004A7200 { size_t operator()(const CityKey_004A7200& k) const { return (k.z & 0xf) | ((k.x & 0xf) << 4); } };
struct CityKeyEq_004A7200 { bool operator()(const CityKey_004A7200& a, const CityKey_004A7200& b) const { return a.x == b.x && a.z == b.z; } };
typedef std::hash_map<CityKey_004A7200, Entry_004A7200*, CityKeyHash_004A7200, CityKeyEq_004A7200> CityMap_004A7200;
uint CreateSerial_004A7200();
void CreateSavePath_004A7200(cRZString* a, uint id, cRZString* b);
bool RenameFile_004A7200(cRZString* a, cRZString* b);
char SetAttr_004A7200(cRZString* a, int b, int c);
bool ReadCity_004A7200(cRZString* a, CityT_004A7200** out);
char WriteCity_004A7200(cRZString* a, CityT_004A7200* c);
struct Region_004A7200 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void f20();
    virtual void f24();
    virtual void vfn_0x28();
    virtual Entry_004A7200* Find(int x, int y);
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void Remove(Entry_004A7200** e);
    char pad[0x4c];
    CityMap_004A7200 tbl;
    char MoveCity(Region_004A7200* dst, CityT_004A7200* city, int x, int y);
};

#pragma code_seg(".text$004A7200")
char Region_004A7200::MoveCity(Region_004A7200* dst, CityT_004A7200* city, int x, int y)
{
    if (dst == this)
        dst = 0;
    Entry_004A7200* ent = Find(x, y);
    if (ent != 0)
    {
        if (ent->city == city)
            return 1;
        Remove(&ent);
    }
    cRZString s1, s2, s3;
    city->f7c(&s1);
    city->f84(&s3);
    uint id = city->Id();
    CityMap_004A7200::iterator b, e, i;
    b = tbl.begin();
    e = tbl.end();
    uint serial = CreateSerial_004A7200();
    do
    {
        for (i = b; i != e; ++i)
            if ((*i).second->city->Id() == id) { id = serial--; break; }
    }
    while (i != e);
    if (dst != 0)
        dst->f24();
    f24();
    char ok = 1;
    if (dst == this)
    {
        s2 = s1;
    }
    else
    {
        CreateSavePath_004A7200(&s3, id, &s2);
        if (!RenameFile_004A7200(&s1, &s2))
            goto fail;
    }
    SetAttr_004A7200(&s2, 2, 1);
    {
        CityT_004A7200* c2 = 0;
        if (ReadCity_004A7200(&s2, &c2))
        {
            c2->SetId(id);
            c2->f18(x, y, 1);
            WriteCity_004A7200(&s2, c2);
            c2->f10();
            c2->Release();
            goto done;
        }
    }
fail:
    ok = 0;
done:
    f20();
    return ok;
}
#pragma code_seg()
