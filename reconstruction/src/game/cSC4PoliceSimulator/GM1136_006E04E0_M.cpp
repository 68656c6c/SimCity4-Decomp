struct S94 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void rdver(unsigned short *p);
    virtual void rd(void *p);
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17();
    virtual char fin();
};
struct Prot94 { char Read_006f5920(S94 *s); };
void FUN_005d9730(S94 *s, unsigned id, void *p, int z);
long FUN_005db3c0(S94 *s, void *p);
// Offsets are counted from the interface part at +16 of the object, where "this" points.
class cSC4PoliceSimulator_006E04E0
{
public:
  bool Read(S94 *stream);

  char unknown_0x00[0xb1];
  bool unknown_0xb1;
  char unknown_0xb2[0x6];
  int unknown_0xb8;
  char unknown_0xbc[0x4];
  int unknown_0xc0;
  int unknown_0xc4;
  int unknown_0xc8;
  int unknown_0xcc;
  int unknown_0xd0;
  int unknown_0xd4;
  int unknown_0xd8;
  int unknown_0xdc;
  int unknown_0xe0;
  int unknown_0xe4;
  int unknown_0xe8;
};

#pragma code_seg(".text$006E04E0")
bool cSC4PoliceSimulator_006E04E0::Read(S94 *stream)
{
    unsigned short ver;
    stream->rdver(&ver);
    if (ver > 8)
    {
        return false;
    }
    if (reinterpret_cast<Prot94 *>(this)->Read_006f5920(stream))
    {
        FUN_005d9730(stream, 0x223e2b67, &unknown_0xc0, 0);
        FUN_005db3c0(stream, &unknown_0xe8);
        FUN_005db3c0(stream, &unknown_0xc4);
        stream->rd(&unknown_0xc8);
        stream->rd(&unknown_0xcc);
        stream->rd(&unknown_0xd0);
        stream->rd(&unknown_0xd4);
        stream->rd(&unknown_0xdc);
        stream->rd(&unknown_0xe4);
        stream->rd(&unknown_0xd8);
        stream->rd(&unknown_0xe0);
        if (ver > 7)
        {
            void **pp = (void **)(&unknown_0xb8);
            S94 *o = (S94 *)*pp;
            if (o)
            {
                *pp = 0;
                o->v2();
            }
            FUN_005d9730(stream, 0xc9c00435, &unknown_0xb8, 0);
        }
    }
    unknown_0xb1 = true;
    return stream->fin() == 0;
}
#pragma code_seg()





