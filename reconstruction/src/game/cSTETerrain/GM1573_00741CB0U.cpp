//@@block 00741CB0
#ifndef VP_
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V1 V1 V4 V4 V4
#define V16 V16 V16 V16 V16 V16 V16
#endif
extern float DAT_00b0d688_00741CB0;
extern const float DAT_00ab3bdc_00741CB0;
__forceinline int FF_741C_00741CB0(float f) { float t = (f - 0.5f) + DAT_00ab3bdc_00741CB0; int i = *(int*)&t - 0x4B400000; int j = i + 1; if (f == (float)j) i = j; return i; }
struct cSTETerrain_00741CB0 {
    V4 V4 V1 virtual int Index(unsigned int x, unsigned int z);
    char pad_u1[0x2c]; unsigned int w, h; char pad_0x38[0x6c - 0x38]; char* tiles;
    unsigned char IsPointHidden(float x, float z);
};
#pragma code_seg(".text$00741CB0")
unsigned char cSTETerrain_00741CB0::IsPointHidden(float x, float z)
{
    unsigned int c_814;
    unsigned short c_653;
    int c_838;
    unsigned int c_10;
    float fz;
    unsigned int c_767;
    {
        int c_184;
        unsigned int c_104;
        unsigned c_304;
        {
            unsigned short c_358;
            {
                unsigned int c_310;
                {
                    unsigned int c_232;
                    {
                        int short fl;
                        {
                            unsigned int c_95;
                            {
                                float a_291;
                                {
                                    unsigned int iz;
                                    float fx;
                                    {
                                        a_291 = (DAT_00b0d688_00741CB0 * x);
                                        {
                                            unsigned int ix = FF_741C_00741CB0(a_291);
                                            {
                                                unsigned int c_528;
                                                {
                                                    unsigned int c_1327 = iz;
                                                    c_528 = c_1327;
                                                }
                                                c_104 = c_528;
                                                {
                                                    {
                                                        unsigned int c_1310 = iz;
                                                        unsigned int c_719 = c_1310;
                                                        {
                                                            c_814 = iz;
                                                            unsigned int c_1161 = iz;
                                                            unsigned int c_1183 = iz;
                                                            float a_1329 = (((((((((((DAT_00b0d688_00741CB0 * z)))))))))));
                                                            iz = FF_741C_00741CB0(a_1329);
                                                        }
                                                    }
                                                    unsigned int c_446 = c_528;
                                                }
                                            }
                                            if (!(!(ix <= w == 0)))
                                            {
                                                {
                                                    unsigned int c_992;
                                                    c_992 = ix;
                                                    {
                                                        c_767 = c_992;
                                                        {
                                                            unsigned int c_480 = c_767;
                                                            {
                                                                c_310 = c_480;
                                                            }
                                                            c_304 = c_480;
                                                        }
                                                    }
                                                    c_838 = c_992;
                                                }
                                                {
                                                    ix = w;
                                                }
                                            }
                                            if (0 == !(iz <= h == 0))
                                            {
                                                {
                                                    unsigned int c_536;
                                                    c_536 = iz;
                                                }
                                                unsigned int c_1199 = iz;
                                                iz = h;
                                            }
                                            {
                                                {
                                                    c_184 = ix;
                                                }
                                                c_95 = c_184;
                                                fx = x - (float)c_95 * 16.0f;
                                                {
                                                    c_232 = iz;
                                                    fz = z - (float)c_232 * 16.0f;
                                                    {
                                                        c_10 = c_232;
                                                        {
                                                            c_653 = fl;
                                                            fl = *(unsigned short*)(tiles + Index(c_95, c_10) * 0x24 + 0x22);
                                                            unsigned short c_954;
                                                            c_954 = fl;
                                                            if (!(c_954 & 0x3000))
                                                            {
                                                                if (fx <= fz)
                                                                    return (c_954 >> 5) & 1;
                                                                return (c_954 >> 6) & 1;
                                                            }
                                                            if (fz + fx > 16.0f)
                                                                return (c_954 >> 6) & 1;
                                                            return (c_954 >> 5) & 1;
                                                            {
                                                                c_358 = c_954;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
#pragma code_seg()



