// flags: vc6pp
extern "C" int F869_00869700_00869700(int x);
#pragma code_seg(".text$00869700")
extern "C" int F869_00869700_00869700(int x)
{
    return x * 2 - (x * x) / 127;
}
#pragma code_seg()
