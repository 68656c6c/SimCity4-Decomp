struct Q990 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual bool Has(unsigned); virtual void vfn_0x24(); virtual void Set(unsigned); virtual void Clear(unsigned); };
#pragma code_seg(".text$00623CE0")
void __stdcall SetQuadTrianglesToDraw_00623CE0(Q990* q, unsigned* t) {
  if (!q->Has(0x40000000)) { q->Set(0x2000000); q->Set(0x4000000); return; }
  switch (*t) {
  case 9: case 0x301: case 0x309: case 0xb00: case 0xb01:
    q->Set(0x1000000); q->Set(0x2000000); q->Clear(0x4000000); return;
  case 0x900: case 0xb0000: case 0x30100: case 0x30900: case 0xb0100:
    q->Set(0x4000000); q->Clear(0x2000000); return;
  case 0xb: case 0x1000003: case 0x100000b: case 0x9000000: case 0x9000003:
    q->Set(0x2000000); q->Clear(0x4000000); return;
  default:
    q->Set(0x2000000); q->Set(0x4000000); return;
  case 0x90000: case 0x3010000: case 0x3090000: case 0xb000000: case 0xb010000:
    q->Set(0x1000000); q->Set(0x4000000); q->Clear(0x2000000); return;
  }
}
#pragma code_seg()



