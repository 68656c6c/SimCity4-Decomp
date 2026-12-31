#include <vector>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct g868j_NO_00612110 { virtual void q0_00612110(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c();
    virtual unsigned Flags(); };
struct g868j_Occ_00612110 { virtual bool QueryInterface(unsigned iid, void** out); virtual void AddRef(); };
struct g868j_LNode_00612110 { g868j_LNode_00612110* next; g868j_LNode_00612110* prev; g868j_Occ_00612110* val; };
struct g868j_List_00612110 { g868j_LNode_00612110* hdr; };
struct g868j_Net_00612110 { virtual void a0_00612110(); virtual void AddRef(); virtual void Release(); virtual void Begin(); virtual void End(); V16 V16 V4 V4 V4 V1 virtual void Destroy(std::vector<unsigned long>* v); };
extern unsigned g868j_masks_00612110[3];
extern unsigned g868j_types_00612110[9];
struct g868j_Mgr_00612110 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10();
  virtual g868j_Net_00612110* GetNet_00612110(unsigned type, int z);
  char pad_0x4[0x68 - 4]; std::vector<unsigned long> pend; char b74;
  void DestroyNetworkOccupants(g868j_List_00612110* l);
};
#pragma code_seg(".text$00612110")
void g868j_Mgr_00612110::DestroyNetworkOccupants(g868j_List_00612110* l)
{
    if (b74)
    {
        g868j_LNode_00612110* h = l->hdr;
        for (g868j_LNode_00612110* n = h->next; n != h; n = n->next)
        {
            n->val->AddRef();
            pend.push_back(*(unsigned long*)&n->val);
        }
        return;
    }
    for (unsigned i = 0; i < 3; ++i)
    {
        std::vector<unsigned long> v;
        unsigned mask = g868j_masks_00612110[i];
        g868j_LNode_00612110* h = l->hdr;
        for (g868j_LNode_00612110* n = h->next; n != h; n = n->next)
        {
            g868j_NO_00612110* no = 0;
            n->val->QueryInterface(0xa821ef94, (void**)&no);
            if (no)
            {
                if (no->Flags() & mask)
                {
                    v.push_back((unsigned long)no);
                    no->AddRef();
                }
                if (no)
                    no->Release();
            }
        }
        if (!v.empty())
        {
            g868j_Net_00612110* net = GetNet_00612110(g868j_types_00612110[i], 0);
            if (net)
                net->AddRef();
            net->Begin();
            net->Destroy(&v);
            net->End();
            net->Release();
        }
    }
}
#pragma code_seg()



