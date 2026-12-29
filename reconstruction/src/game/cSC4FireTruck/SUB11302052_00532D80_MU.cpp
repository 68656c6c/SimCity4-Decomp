//@@block 00532D80
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
struct Tw17_00532D80 { int x; float GetCurrent(); };
struct T17_00532D80 {
    V16 V4 V4 V1 V1 virtual int GetY_00532D80();
    V4 V4 V1 V1 V1 virtual float GetSpeed_00532D80();
    V16 V16 V16 V4 V4 V4 V1 V1 V1 virtual void SetX_00532D80(int a, int b);
    char pad_0xad[0x19c]; Tw17_00532D80 tw; char pad_0xad2[0x128]; int state; char pad_0xad3[0x10]; void* crew;
    void Release(); void Create(); bool Base(int cmd, bool b); bool HandlePlayerDriveCommand(int cmd, bool b);
};
#pragma code_seg(".text$00532D80")
bool T17_00532D80::HandlePlayerDriveCommand(int cmd, bool b)
{
    if (crew && (cmd == 0 || cmd == 1))
        Release();
    if (cmd == 7)
    {
        if (b)
        {
            if (crew)
            {
                state = 2;
                SetX_00532D80(7, GetY_00532D80());
                Release();
            }
            else
            {
                float f = (float)fabs(tw.GetCurrent());
                if (f < 0.001f)
                {
                    state = 5;
                    SetX_00532D80(7, GetY_00532D80());
                    Create();
                }
            }
        }
    }
    else if (cmd == 8 && !crew)
    {
        float f = GetSpeed_00532D80();
        if (f < 0.001f)
        {
            state = 5;
            SetX_00532D80(7, GetY_00532D80());
            Create();
        }
    }
    return Base(cmd, b);
}
#pragma code_seg()







// submitted: wave5-a; model claude-opus-5-5
