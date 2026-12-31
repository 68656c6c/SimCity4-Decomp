#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V8 V4 V4
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

struct IGZIStream {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual bool GetUint16(unsigned short&); virtual void vfn_0x20(); virtual bool GetUint32(unsigned long&);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual bool GetError(); };
struct IVariant { V1 V1 V1 virtual int GetType(); V64 V16 V16 V16 V8 V1 V1 virtual int f1f8(); };
struct gm1012_IProp { virtual void vfn_0x00(); virtual int AddRef(); virtual int Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual IVariant* GetPropertyValue();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual bool Read(IGZIStream*); };
struct gm1012_Var { void* Ctor(); };
extern void* gm1012_vt_aa6c54[];
extern void* gm1012_vt_aa6988[];
extern void* gm1012_vt_aa6788[];
struct gm1012_Prop { void* vt; void* vt2; char d[0x10]; int m18; };
struct PoolData { int a, b; void* freeList; int count; };
struct PropAllocator { int a; PoolData* d; void* Grow(); };
extern PropAllocator g_propAlloc;
struct PropVec { gm1012_IProp** b; gm1012_IProp** e; gm1012_IProp** c; gm1012_IProp** erase(gm1012_IProp**, gm1012_IProp**); };
struct cSCPropertyHolder {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual bool AddProperty(gm1012_IProp*, bool);
    char pad_u1[4];
    PropVec props;
    bool Read(IGZIStream*);
};

#pragma code_seg(".text$005FF280")
bool cSCPropertyHolder::Read(IGZIStream* s)
{
    unsigned short ver;
    s->GetUint16(ver);
    if (ver != 2)
    {
        return false;
    }
    unsigned long n;
    s->GetUint32(n);
    props.erase(props.b, props.e);
    while (n--)
    {
        unsigned long id;
        s->GetUint32(id);
        void* m = g_propAlloc.d->freeList;
        if (!m)
        {
            m = g_propAlloc.Grow();
        }
        g_propAlloc.d->freeList = *(void**)m;
        g_propAlloc.d->count++;
        {
            gm1012_Prop* pm = (gm1012_Prop*)m;
            pm->vt = gm1012_vt_aa6c54;
            ((gm1012_Var*)&pm->vt2)->Ctor();
            pm->vt = gm1012_vt_aa6988;
            pm->vt2 = gm1012_vt_aa6788;
            pm->m18 = 0;
        }
        gm1012_IProp* p = (gm1012_IProp*)m;
        gm1012_IProp* c_14 = p;
        c_14->AddRef();
        if (c_14->Read(s))
        {
            IVariant* v = c_14->GetPropertyValue();
            if (v->GetType() != 0 && (v->GetType() != 0x10 || v->f1f8() == 0))
            {
                AddProperty(c_14, false);
            }
        }
        c_14->Release();
    }
    return s->GetError() == false;
}
#pragma code_seg()
