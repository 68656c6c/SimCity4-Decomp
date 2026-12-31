#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct G1002l_Obj_004C8760 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual int Get(); };
struct G1002l_Win_004C8760 { V16 V16 V4 V1 virtual bool Find(unsigned, unsigned, G1002l_Obj_004C8760**); };
struct G1002l_Svc_004C8760 { V16 V16 V16 V1 virtual bool GetRange(unsigned, int*); virtual bool GetVal(unsigned, float*); virtual void SetVal(unsigned, float*); };
extern G1002l_Svc_004C8760* g1002_b43da0_004C8760;
bool __cdecl G1002l_SetSlider_004C8760(G1002l_Win_004C8760*, unsigned, int, int, int, int, int, unsigned, void*, int, int);
#pragma code_seg(".text$004C8760")
bool __cdecl G1002l_Cb_004C8760(G1002l_Win_004C8760* w, unsigned id, bool get, unsigned key)
{
    if (get)
    {
        float val = 0.0f;
        if (g1002_b43da0_004C8760->GetVal(key, &val))
        {
            int r[2];
            r[0] = 0;
            r[1] = 0;
            if (!g1002_b43da0_004C8760->GetRange(key, r))
            {
                return false;
            }
            float t = val * 100.0f + 12582912.0f;
            return G1002l_SetSlider_004C8760(w, id, 1, 0, *(int*)&t - 0x4b400000, r[0], r[1], key, (void*)G1002l_Cb_004C8760, 0, 0);
        }
        else
        {
            return false;
        }
    }
    else
    {
        int v;
        {
            G1002l_Obj_004C8760* o;
            if (w && w->Find(id, 0x21325207, &o))
            {
                v = o->Get();
                o->Release();
            }
        }
        {
            float f = (float)v;
            f *= 0.01f;
            g1002_b43da0_004C8760->SetVal(key, &f);
        }

        return true;
    }
}
#pragma code_seg()


