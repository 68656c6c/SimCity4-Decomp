extern float DAT_00b09964, DAT_00a81054, DAT_00a81228;
class cSC4Automaton_00505AB0
{
public:
  virtual int vfn_0x00();
  virtual int vfn_0x04();
  virtual int vfn_0x08();
  virtual int vfn_0x0c();
  virtual int vfn_0x10();
  virtual int vfn_0x14();
  virtual int vfn_0x18();
  virtual int vfn_0x1c();
  virtual int vfn_0x20();
  virtual int vfn_0x24();
  virtual int vfn_0x28();
  virtual int vfn_0x2c();
  virtual int vfn_0x30();
  virtual int vfn_0x34();
  virtual int vfn_0x38();
  virtual int vfn_0x3c();
  virtual int vfn_0x40();
  virtual int vfn_0x44();
  virtual int vfn_0x48();
  virtual int vfn_0x4c();
  virtual int vfn_0x50();
  virtual int vfn_0x54();
  virtual int vfn_0x58();
  virtual int vfn_0x5c();
  virtual int vfn_0x60();
  virtual int vfn_0x64();
  virtual int vfn_0x68();
  virtual int vfn_0x6c();
  virtual int vfn_0x70();
  virtual int vfn_0x74();
  virtual int vfn_0x78();
  virtual bool vfn_0x7c(int flag);
  float GetSpeedModifier();
};

#pragma code_seg(".text$00505AB0")
float cSC4Automaton_00505AB0::GetSpeedModifier()
{
    if (vfn_0x7c(0x80)) {
        if (DAT_00b09964 > DAT_00a81054) return DAT_00a81228;
        return DAT_00a81054;
    }
    return DAT_00b09964;
}
#pragma code_seg()
