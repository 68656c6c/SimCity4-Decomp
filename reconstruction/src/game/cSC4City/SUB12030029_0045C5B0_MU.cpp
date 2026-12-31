typedef unsigned int uint;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct IOut_0045C5B0 {
    V4 V1 virtual void w8(unsigned char); V1 virtual void w16(uint); virtual void w32(uint); virtual void wS32(uint);
    V1 V1 virtual void wf(uint); V1 V1 virtual void wstr(void*); V1 V1 virtual char err();
    V16 V1 V1 virtual void w94(uint);
    V4 V4 V4 V1 virtual void wcc(char*, uint);
};
struct IMgr_0045C5B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void begin(); virtual void get(char*, uint*); };
struct AutoRec_0045C5B0 { int a; int b; IOut_0045C5B0* s; int d; void init(IOut_0045C5B0*, uint, uint, int, int); unsigned char fini(); };
struct VecC_0045C5B0 { char* b; char* e; char* c; void fill(char*, uint, const char&); };
struct CityBase_0045C5B0 { char retained(void*); };
struct PropH_0045C5B0 { char write(IOut_0045C5B0*); };
extern "C" char SC4WriteGZSerializable_0045C5B0(IOut_0045C5B0*, uint);
extern "C" void* SC4GetIGZDBSegment_0045C5B0(IOut_0045C5B0*);
extern "C" void rz_free_0045C5B0(char*);
extern IMgr_0045C5B0* g_city_mgr_0045C5B0;
struct CityS_0045C5B0 { char Write(IOut_0045C5B0* s); 
    char unknown_0x00[0x1d]; unsigned char field_0x1d; char unknown_0x1e[0x2]; unsigned char field_0x20; char unknown_0x21[0x7]; uint field_0x28;
    uint field_0x2c; uint field_0x30; uint field_0x34; uint field_0x38; uint field_0x3c; uint field_0x40;
    char unknown_0x44[0xa0]; uint field_0xe4; uint field_0xe8; uint field_0xec; uint field_0xf0; char unknown_0xf4[0x4];
    uint field_0xf8; uint field_0xfc; uint field_0x100; uint field_0x104; uint field_0x108; uint field_0x10c;
    uint field_0x110; uint field_0x114; char unknown_0x118[0xe4]; unsigned char field_0x1fc;
};
#define I__0045C5B0(o) (*(uint*)((char*)this+(o)))
#define W__0045C5B0(o) SC4WriteGZSerializable_0045C5B0(s, I__0045C5B0(o))
#pragma code_seg(".text$0045C5B0")
char CityS_0045C5B0::Write(IOut_0045C5B0* s)
{
    char r_286 = 0;
    if (!(s->err()))
    {
        s->w16(0xc);
        ((PropH_0045C5B0*)((char*)this + 4))->write(s);
        s->wS32(field_0x28);
        s->wS32(field_0x2c);
        s->w32(field_0x30);
        s->w32(field_0x34);
        s->w32(field_0x38);
        s->w32(field_0x3c);
        s->wS32(field_0x40);
        s->w8(field_0x1d);
        s->w8(field_0x20);
        s->wstr((char*)this + 0x6c);
        s->wstr((char*)this + 0x80);
        s->wstr((char*)this + 0x94);
        s->wstr((char*)this + 0xa8);
        s->wstr((char*)this + 0xbc);
        s->wstr((char*)this + 0xd0);
        s->wf(field_0xe4);
        s->wf(field_0xe8);
        s->wf(field_0xec);
        s->wS32(field_0xf0);
        s->wf(field_0xf8);
        s->wf(field_0xfc);
        s->wf(field_0x100);
        s->wf(field_0x104);
        s->wf(field_0x108);
        s->wf(field_0x10c);
        s->w32(field_0x110);
        s->w32(field_0x114);
        W__0045C5B0(0x120);
        W__0045C5B0(0x118);
        W__0045C5B0(0x11c);
        W__0045C5B0(0x124);
        W__0045C5B0(0x128);
        W__0045C5B0(0x12c);
        W__0045C5B0(0x130);
        W__0045C5B0(0x13c);
        W__0045C5B0(0x140);
        W__0045C5B0(0x144);
        W__0045C5B0(0x148);
        W__0045C5B0(0x1ac);
        W__0045C5B0(0x1b0);
        W__0045C5B0(0x1b4);
        W__0045C5B0(0x1b8);
        W__0045C5B0(0x134);
        W__0045C5B0(0x138);
        W__0045C5B0(0x150);
        W__0045C5B0(0x154);
        W__0045C5B0(0x158);
        W__0045C5B0(0x15c);
        W__0045C5B0(0x160);
        W__0045C5B0(0x164);
        W__0045C5B0(0x168);
        W__0045C5B0(0x16c);
        W__0045C5B0(0x170);
        W__0045C5B0(0x174);
        W__0045C5B0(0x178);
        W__0045C5B0(0x17c);
        W__0045C5B0(0x180);
        W__0045C5B0(0x184);
        W__0045C5B0(0x188);
        W__0045C5B0(0x18c);
        W__0045C5B0(0x190);
        W__0045C5B0(0x194);
        W__0045C5B0(0x198);
        W__0045C5B0(0x19c);
        W__0045C5B0(0x1a0);
        W__0045C5B0(0x1a8);
        W__0045C5B0(0x1dc);
        W__0045C5B0(0x1d8);
        W__0045C5B0(0x1e0);
        W__0045C5B0(0x1c8);
        W__0045C5B0(0x1cc);
        W__0045C5B0(0x1d0);
        W__0045C5B0(0x1d4);
        W__0045C5B0(0x1c0);
        W__0045C5B0(0x1c4);
        W__0045C5B0(0x1ec);
        W__0045C5B0(0x1f0);
        W__0045C5B0(0x14c);
        W__0045C5B0(0x1e4);
        W__0045C5B0(0x1f8);
        s->w8(field_0x1fc);
        {
            IMgr_0045C5B0* p = g_city_mgr_0045C5B0;
            if (p)
            {
                p->begin();
            }
            AutoRec_0045C5B0 rec;
            rec.init(s, 0x89d9b9ee, 0x69d9b9f1, 0, 1);
            if (rec.s && p != 0)
            {
                uint len = 0;
                VecC_0045C5B0 v;
                v.b = 0;
                v.e = 0;
                v.c = 0;
                p->get(0, &len);
                v.fill(0, len, 0);
                char* d = v.b;
                p->get(d, &len);
                rec.s->w94(len);
                rec.s->wcc(d, len);
                if (d)
                {
                    rz_free_0045C5B0(d);
                }
            }
            rec.fini();
        }
        ((CityBase_0045C5B0*)((char*)this - 8))->retained(SC4GetIGZDBSegment_0045C5B0(s));
        r_286 = s->err() == 0;
    }
    return r_286;
}
#pragma code_seg()
