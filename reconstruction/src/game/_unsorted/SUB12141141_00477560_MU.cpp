struct IStream_00477560 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool ReadUint8(unsigned char&);
    virtual void vfn_0x18(); virtual bool ReadUint16(unsigned short&);
    virtual bool ReadInt32(int&);
    virtual bool ReadUint32(unsigned&);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual bool GetError();
};
struct Str_00477560 { int d[4]; };
void FUN_005da550_00477560(IStream_00477560*, Str_00477560*);
struct A477_00477560 { virtual void a0_00477560(); int a4; };
struct B477_00477560 { virtual bool Read(IStream_00477560* s); bool ReadBase_00477560(IStream_00477560* s); };
struct C477_00477560 : A477_00477560, B477_00477560 {
    char p0c[0x38 - 0x0c]; Str_00477560 name; char p48[0x5c - 0x48];
    unsigned id; int kind; bool flag;
    void Update_00477560();
    bool Read(IStream_00477560* s);
};
#pragma code_seg(".text$00477560")
bool C477_00477560::Read(IStream_00477560* s)
{
    unsigned short ver;
    s->ReadUint16(ver);
    if (ver != 3)
        return false;
    bool ok = ReadBase_00477560(s);
    if (ok)
    {
        s->ReadUint32(id);
        s->ReadInt32(kind);
        FUN_005da550_00477560(s, &name);
        unsigned char b;
        s->ReadUint8(b);
        flag = b == 1;
        Update_00477560();
    }
    return ok && !s->GetError();
}
#pragma code_seg()
