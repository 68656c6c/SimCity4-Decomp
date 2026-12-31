struct cIGZPersistDBSerialRecord_00745800 { virtual void r0(); virtual void r1(); virtual void r2(); virtual void r3(); virtual void r4(); virtual void r5(); virtual void r6(); virtual void r7(); virtual void r8();
  virtual void WriteCount(int v); virtual void r10(); virtual void r11(); virtual void WriteAltitude(int v); };
struct cSC4AutoSaveStream_00745800 { int a, b; cIGZPersistDBSerialRecord_00745800 *obj; int d;
  unsigned Open_005D9F00(unsigned x, unsigned id1, unsigned id2, int p, int f);
  char IsOpen();
  void Close_005D9D50(); };
struct tVertex_00745800 { int v; char rest[0x20]; };
struct cSTETerrain_00745800 { char pad[0x28]; int c28; int c2c; char pad2[8]; int c38; int c3c; char pad3[0x6c - 0x40]; tVertex_00745800 *rows;
  char SaveEdgeAltitudes(int mode, unsigned x); };

#pragma code_seg(".text$00745800")
// Saves the altitudes along one edge of the terrain grid (mode 0 to 3) in a record of its own.
// Name from the pairing with the Mac build (likely, not proven).
char cSTETerrain_00745800::SaveEdgeAltitudes(int mode, unsigned x)
{
    cSC4AutoSaveStream_00745800 l;
    l.Open_005D9F00(x, 0xa9dd6ff4, 0xe98f9525, mode + 100, 1);
    if (l.IsOpen())
    {
        if (mode == 0 || mode == 2) {
            int hi = c2c * c38;
            int i = 0;
            if (mode == 2) {
                i = c28;
                hi += i;
            }
            l.obj->WriteCount(c3c);
            for (; i <= hi; i += c38)
                l.obj->WriteAltitude(rows[i].v);
        } else {
            int hi = c28;
            int lo = 0;
            if (mode == 3) {
                int first = c38 * c2c;
                hi += first;
                lo = first;
            }
            l.obj->WriteCount(c38);
            for (int i = lo; i <= hi; i++)
                l.obj->WriteAltitude(rows[i].v);
        }
        l.Close_005D9D50();
        return 1;
    }
    l.Close_005D9D50();
    return 0;
}
#pragma code_seg()

// submitted: 68656c6c; model claude-opus-5-6
