//@@block 00518950
#include <hash_map>
#include <list>
struct G223O_00518950_00518950 {
  virtual void v0_00518950(); virtual void v1_00518950(); virtual void v2_00518950(); virtual void v3(); virtual void v4(); virtual void v5_00518950();
  virtual void v6_00518950(); virtual void v7_00518950(); virtual void v8_00518950(); virtual void v9_00518950(); virtual void v10_00518950(); virtual void v11_00518950();
  virtual bool M30(int a);
  virtual void v13_00518950(); virtual void v14_00518950(); virtual void v15_00518950(); virtual void v16_00518950(); virtual void v17_00518950(); virtual void v18_00518950();
  virtual void v19_00518950(); virtual void v20_00518950(); virtual void v21_00518950(); virtual void v22_00518950(); virtual void v23_00518950(); virtual void v24_00518950();
  virtual void v25_00518950(); virtual void v26_00518950();
  virtual void M6c();
};
struct G223Sub_00518950_00518950 { void Add_00517B70(G223O_00518950_00518950 *o); };
typedef std::hash_map<unsigned long, std::list<G223O_00518950_00518950*> > M223_00518950;
struct G223_00518950_00518950 {
    char pad_0xad[0x1c]; G223Sub_00518950_00518950 sub; char pad_0xad2[0x58 - 0x1c - 1]; M223_00518950 m;
    void F();
};
#pragma code_seg(".text$00518950")
void G223_00518950_00518950::F()
{
    M223_00518950::iterator it; for (it = m.begin(); it != m.end(); ++it)
    {
        std::list<G223O_00518950_00518950*> &l = (*it).second;
        for (std::list<G223O_00518950_00518950*>::iterator p = l.begin(); p != l.end(); ++p)
        {
            G223O_00518950_00518950 *o = *p;
            if (o->M30(1))
            {
                sub.Add_00517B70(o);
                o->M6c();
            }
        }
    }
}
#pragma code_seg()

