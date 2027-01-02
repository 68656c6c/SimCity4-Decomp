struct G231X_005FD080_005FD080 { char unknown_0x00[0x18]; bool Q(unsigned id, void **out); };
struct G231Y_005FD080_005FD080 { bool Q(unsigned id, void **out); };
struct G231B2_005FD080_005FD080 { virtual void v0_005FD080(); virtual void AddRef(); G231X_005FD080_005FD080 x;
  __forceinline bool QueryInterface(unsigned id, void **out) { switch (id) { case 1: case 0x452160ec: *out = this; AddRef(); return true; } return x.Q(id, out); } };
struct G231M0_005FD080_005FD080 { virtual void v0_005FD080(); virtual void AddRef();
  G231B2_005FD080_005FD080 b2; G231Y_005FD080_005FD080 y;
  bool QueryInterface(unsigned id, void **out); };
#pragma code_seg(".text$005FD080")
bool G231M0_005FD080_005FD080::QueryInterface(unsigned id, void **out)
{
    // KEEP-WORSE (old draft returned before setting *out for 0xe52184ab)
    switch (id)
    {
    case 0x452160ec:
        *out = this ? &b2 : 0;
        AddRef();
        return true;
    case 0xe52184ab:
        *out = this;
        AddRef();
        return true;
    default:
        if (b2.QueryInterface(id, out))
        {
            return true;
        }
        return y.Q(id, out);
    }
}
#pragma code_seg()









