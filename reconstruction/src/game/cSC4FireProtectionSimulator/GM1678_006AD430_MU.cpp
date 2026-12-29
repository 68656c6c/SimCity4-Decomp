//@@block 006AD430
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Obj_6ad_006AD430 { V4 V1 V1 virtual unsigned int GetID(); };
struct X_6ad_006AD430 { V4 V4 V1 V1 virtual float* GetVal(); V16 V1 virtual bool Test(unsigned int, int); };
struct Info_6ad_006AD430 { unsigned int id; int pad[6]; float val; };
struct M74_6ad_006AD430 { V16 V4 V4 V4 virtual X_6ad_006AD430* Get(unsigned int); V16 V4 V1 V1 virtual bool Find(unsigned int, int, Info_6ad_006AD430*); };
struct Y_6ad_006AD430 { V16 V4 V4 V4 virtual bool IsX(); };
struct G08_6ad_006AD430 { V4 V4 V4 V1 V1 virtual Y_6ad_006AD430* GetY(Obj_6ad_006AD430*); };
struct Curve_6ad_006AD430 { float GetOutputValue(float); char pad[0x14]; };
struct F_6ad_006AD430 { float v; F_6ad_006AD430(float a) : v(a) {} };
struct Sim_6ad_006AD430 {
    V16 V1 V1 virtual bool Check(Obj_6ad_006AD430*);
    char pad_0x4[0x70]; M74_6ad_006AD430* m74; char pad_0x78[0x38]; int mb0; char pad_0xb4[0x20];
    Curve_6ad_006AD430 curve; float me8; char pad_0xec[0x14]; float m100;
    F_6ad_006AD430 Calc(Obj_6ad_006AD430* o);
};
extern G08_6ad_006AD430* DAT_00b43d08_006AD430;
extern float DAT_00b0d28c_006AD430;
#pragma code_seg(".text$006AD430")
F_6ad_006AD430 Sim_6ad_006AD430::Calc(Obj_6ad_006AD430* o)
{
    unsigned int id = o->GetID();
    Info_6ad_006AD430 info;
    info.val = 0;
    float f = 0;
    if (m74->Find(id, mb0, &info))
    {
        X_6ad_006AD430* x = m74->Get(info.id);
        if (x)
        {
            if (x->Test(id, mb0))
            {
                *(int*)&f = *(int*)&info.val;
            }
            else
            {
                *(int*)&f = *(int*)x->GetVal();
            }
        }
        else
        {
            *(int*)&f = *(int*)&DAT_00b0d28c_006AD430;
        }
    }
    f = curve.GetOutputValue(f * 100.0f) * 0.01f;
    Y_6ad_006AD430* y = DAT_00b43d08_006AD430->GetY(o);
    if (y && !y->IsX())
    {
        f = f * m100;
    }
    if (Check(o))
    {
        f = f * me8;
    }
    return F_6ad_006AD430(f);
}
#pragma code_seg()




