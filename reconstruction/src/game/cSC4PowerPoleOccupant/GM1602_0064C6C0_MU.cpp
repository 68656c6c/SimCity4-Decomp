#undef _STLP_NO_FORCE_INSTANTIATE  // main 26 Nov: this source matches only with forced instantiation (ix1)
struct Bnd_0064C6C0 { void Release(); };
#include <hash_map>
typedef std::hash_map<unsigned long, Bnd_0064C6C0*> HMap_0064C6C0;
extern HMap_0064C6C0 DAT_00b46784_0064C6C0;
extern unsigned DAT_00b0c0a8_0064C6C0;
struct RKey_0064C6C0 { unsigned type, group, inst; };
struct RM_0064C6C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual char Get(RKey_0064C6C0 *k, Bnd_0064C6C0 **out); };
extern RM_0064C6C0 *DAT_00b46758_0064C6C0;
struct View_0064C6C0 { char pad_u1[0x14]; unsigned m14; unsigned m18; };
struct PPO_0064C6C0 { char pad_u2[0xc0]; unsigned mc0, mc4; char LoadModel_0064C6C0(); void CreateFloor_0064C6C0(); void CreateWalls_0064C6C0(); void ChangeZoomLevel(View_0064C6C0 *v); };
#pragma code_seg(".text$0064C6C0")
void PPO_0064C6C0::ChangeZoomLevel(View_0064C6C0 *v)
{
    HMap_0064C6C0::iterator it = DAT_00b46784_0064C6C0.begin();
    RKey_0064C6C0 key;
    key.group = 0;
    key.inst = 0;
    key.type = 0x7ab50e44;
    unsigned zoom = v->m14;
    if (DAT_00b0c0a8_0064C6C0 != zoom)
    {
        DAT_00b0c0a8_0064C6C0 = zoom;
        for (; it != DAT_00b46784_0064C6C0.end(); ++it)
        {
            Bnd_0064C6C0 **pb = &(*it).second;
            if (*pb)
            {
                (*pb)->Release();
                *pb = 0;
            }
            key.group = 0x1abe787d;
            key.inst = (*it).first;
            if (!DAT_00b46758_0064C6C0->Get(&key, pb))
            {
                key.group = 0x1abe787d;
                DAT_00b46758_0064C6C0->Get(&key, pb);
            }
        }
    }
    mc0 = v->m18;
    mc4 = v->m14;
    LoadModel_0064C6C0();
    CreateFloor_0064C6C0();
    CreateWalls_0064C6C0();
}
#pragma code_seg()

