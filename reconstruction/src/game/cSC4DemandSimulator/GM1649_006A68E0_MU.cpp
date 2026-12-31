struct Demand_006A68E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void SetValue(float v); };
struct DMap_006A68E0 { Demand_006A68E0*& operator[](const unsigned long& k); };
struct Src_006A68E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual int GetInt(int k); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual float* GetScale();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48();
    virtual void SetFloat(int k, float v); };
struct Sim_006A68E0 { char pad_u1[0x50]; DMap_006A68E0 demand; void OnMessage(Src_006A68E0* s, int type, float f); };
#pragma code_seg(".text$006A68E0")
void Sim_006A68E0::OnMessage(Src_006A68E0* s, int type, float f)
{
    switch (type)
    {
    case 0x1010:
    case 0x1020:
    case 0x1030:
    {
        int a = s->GetInt(type);
        int b = s->GetInt(type + 1);
        float ratio;
        if (a > 0)
        {
            ratio = (float)b / a;
        }
        else
        {
            ratio = 0.8f;
        }
        f = ratio * *s->GetScale() * f;
        int k1 = type + 0x1101;
        int k2 = type + 0x1102;
        int k3 = type + 0x1103;
        int k4 = type + 0x1104;
        int v1 = s->GetInt(k1);
        int v2 = s->GetInt(k2);
        int v3 = s->GetInt(k3);
        int v4 = s->GetInt(k4);
        int tot = v4 + v3 + v2 + v1;
        if (tot == 0)
        {
            v1 = v1 + 1;
            tot = 1;
        }
        float f1 = v1 * f / ((float)tot);
        float f2 = v2 * f / ((float)tot);
        float f3 = v3 * f / ((float)tot);
        {
            float f4 = v4 * f / ((float)tot);
            unsigned long key = k1 + 0x10000;
            demand[key]->SetValue(f1);
            key = k2 + 0x10000;
            demand[key]->SetValue(f2);
            key = k3 + 0x10000;
            demand[key]->SetValue(f3);
            key = k4 + 0x10000;
            demand[key]->SetValue(f4);
            s->SetFloat(k1, f1);
            s->SetFloat(k2, f2);
            s->SetFloat(k3, f3);
            s->SetFloat(k4, f4);
        }
    }
    }
}
#pragma code_seg()


