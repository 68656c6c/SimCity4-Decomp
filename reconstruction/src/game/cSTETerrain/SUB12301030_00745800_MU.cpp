#include "cSTETerrain.h"
struct cIGZPersistDBSerialRecord_00745800 { virtual void r0(); virtual void r1(); virtual void r2(); virtual void r3(); virtual void r4(); virtual void r5(); virtual void r6(); virtual void r7(); virtual void r8();
  virtual void WriteCount(int v); virtual void r10(); virtual void r11(); virtual void WriteAltitude(float altitude); };
struct cSC4AutoSaveStream_00745800 { int a, b; cIGZPersistDBSerialRecord_00745800 *obj; int d;
  unsigned Open_005D9F00(cIGZPersistDBSegment *segment, unsigned id1, unsigned id2, int p, int f);
  char IsOpen();
  void Close_005D9D50(); };

#pragma code_seg(".text$00745800")
// Saves the altitudes along one edge of the terrain grid (mode 0 to 3) in a record of its own.
// Name from the pairing with the Mac build (likely, not proven).
bool cSTETerrain::SaveEdgeAltitudes(int32_t mode, cIGZPersistDBSegment *segment) const
{
    cSC4AutoSaveStream_00745800 l;
    l.Open_005D9F00(segment, 0xa9dd6ff4, 0xe98f9525, mode + 100, 1);
    if (l.IsOpen())
    {
        if (mode == 0 || mode == 2) {
            int hi = cellCountZ * vertexCountX;
            int i = 0;
            if (mode == 2) {
                i = cellCountX;
                hi += i;
            }
            l.obj->WriteCount(vertexCountZ);
            for (; i <= hi; i += vertexCountX)
                l.obj->WriteAltitude(vertices[i].height);
        } else {
            int hi = cellCountX;
            int lo = 0;
            if (mode == 3) {
                int first = vertexCountX * cellCountZ;
                hi += first;
                lo = first;
            }
            l.obj->WriteCount(vertexCountX);
            for (int i = lo; i <= hi; i++)
                l.obj->WriteAltitude(vertices[i].height);
        }
        l.Close_005D9D50();
        return 1;
    }
    l.Close_005D9D50();
    return 0;
}
#pragma code_seg()
