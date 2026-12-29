//@@block 005781E0
struct G334Sub_005781E0 { void Dtor_005650a0(); };
struct G334Base_005781E0 { void Dtor_0090d990(); };
struct G334B8_005781E0 { unsigned vp8; unsigned vpc; void Fn_00577a70(); };
struct G334_005781E0 { unsigned vp0; char pad_0xad4[4]; G334B8_005781E0 b8; char b10; char pad_0xad[3]; G334Sub_005781E0 s14; char pad_0x15[7]; G334Sub_005781E0 s1c; char pad_0x1d[3]; G334Sub_005781E0 s20;
  void Dtor_005781E0(); };
#pragma code_seg(".text$005781E0")
void G334_005781E0::Dtor_005781E0()
{
    vp0 = 0xa9e364;
    b8.vp8 = 0xa9e334;
    b8.vpc = 0xa9e324;
    if (b10) b8.Fn_00577a70();
    s20.Dtor_005650a0();
    s1c.Dtor_005650a0();
    s14.Dtor_005650a0();
    ((G334Base_005781E0 *)this)->Dtor_0090d990();
}
#pragma code_seg()


