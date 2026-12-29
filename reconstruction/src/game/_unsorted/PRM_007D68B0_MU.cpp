#include <math.h>
extern "C" float __cdecl sqrtf(float);
extern const float DAT_00b0dc8c_007D68B0;
extern const float DAT_00b0dca0_007D68B0;
struct G228_007D68B0_007D68B0 {
 char pad_0xad[0x4c]; float nx, ny, nz;
 void Bend(float* out, float* in, float s);
};
//@@block 007D68B0
#pragma code_seg(".text$007D68B0")
void G228_007D68B0_007D68B0::Bend(float* out, float* in, float s)
{
    float k = DAT_00b0dc8c_007D68B0 * s * 0.01;
    float t[3];
    t[0] = k * nx;
    t[1] = k * ny;
    t[2] = k * nz;
    float x = t[0] + in[0];
    float y = t[1] + in[1];
    float z = t[2] + in[2];
    float l = x * x + y * y + z * z;
    if (l > 0.0f)
    {
        s = (float)(DAT_00b0dca0_007D68B0 / sqrtf(l));
        x *= s;
        y *= s;
        z *= s;
    }
    out[0] = x;
    out[1] = y;
    out[2] = z;
}
#pragma code_seg()
