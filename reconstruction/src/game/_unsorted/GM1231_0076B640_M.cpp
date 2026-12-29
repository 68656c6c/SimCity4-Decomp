//@@block 0076B640



















struct gm1231_A76B { virtual void a0(); char pad_0x4[0xd8 - 4]; };
struct gm1231_B76B { virtual void b0(); char pad_u1[0x22c - 0xd8 - 4]; };
struct gm1231_D76B : gm1231_A76B, gm1231_B76B { };
struct gm1231_C76B { virtual void c0(); gm1231_B76B *ToB(); };
#pragma code_seg(".text$0076B640")
gm1231_B76B *gm1231_C76B::ToB()
{
  gm1231_D76B *d = (gm1231_D76B *)((char *)this - 0x22c); return d ? (gm1231_B76B *)((char *)this - 0x154) : 0;
}








































































