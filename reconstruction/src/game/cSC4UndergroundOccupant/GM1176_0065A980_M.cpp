#include "SC4MessageIDs.h"
struct G230J_O {
  virtual void G230J_O_0();
  virtual void AddRef();
  virtual void Release();
  virtual void G230J_O_3();
  virtual void G230J_O_4();
  virtual void M14(unsigned v);
  virtual void G230J_O_6();
  virtual void G230J_O_7();
  virtual void G230J_O_8();
  virtual void G230J_O_9();
  virtual void G230J_O_10();
  virtual void G230J_O_11();
  virtual void M30(void* o);
  virtual void G230J_O_13();
  virtual void G230J_O_14();
  virtual void G230J_O_15();
  virtual void M40(int v);
  virtual void G230J_O_17();
  virtual void G230J_O_18();
  virtual void G230J_O_19();
  virtual void G230J_O_20();
  virtual void M54(unsigned v);
  virtual void G230J_O_22();
  virtual void G230J_O_23();
  virtual void G230J_O_24();
  virtual void G230J_O_25();
  virtual void M68(unsigned v);
  virtual void G230J_O_27();
  virtual void G230J_O_28();
  virtual void G230J_O_29();
  virtual void G230J_O_30();
  virtual void G230J_O_31();
  virtual void G230J_O_32();
  virtual void M84(void* o);
};
struct G230J_L { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void M10(G230J_O *o, int x); };
struct G230J_M { G230J_O *Ctor_009134D6(); };
void *__cdecl G230J_New_009133DA(unsigned n);
extern G230J_L *DAT_00b43ccc;
extern G230J_L *DAT_00b23194;
struct G230J_P { virtual void p0(); };
struct G230J_S {
  virtual void G230J_S_0();
  virtual void G230J_S_1();
  virtual void G230J_S_2();
  virtual void G230J_S_3();
  virtual void G230J_S_4();
  virtual void G230J_S_5();
  virtual void G230J_S_6();
  virtual int GetV();
  virtual void G230J_S_8();
  virtual void G230J_S_9();
  virtual void G230J_S_10();
  virtual void G230J_S_11();
  virtual void G230J_S_12();
  virtual void G230J_S_13();
  virtual void G230J_S_14();
  virtual void G230J_S_15();
  virtual void G230J_S_16();
  virtual void G230J_S_17();
  virtual void G230J_S_18();
  virtual void G230J_S_19();
  virtual void G230J_S_20();
  virtual void G230J_S_21();
  virtual void G230J_S_22();
  virtual void G230J_S_23();
  virtual void G230J_S_24();
  virtual void G230J_S_25();
  virtual void G230J_S_26();
  virtual void G230J_S_27();
  virtual void G230J_S_28();
  virtual void G230J_S_29();
  virtual void G230J_S_30();
  virtual void G230J_S_31();
  virtual bool Q80(int x);
};
struct G230J_D;
struct G230J_X : G230J_S {
    void Base_005E9010(unsigned id, unsigned x);
    void PostOccupantMessage(unsigned id, unsigned x);
};
struct G230J_D : G230J_P, G230J_X {};
#pragma code_seg(".text$0065A980")
void G230J_X::PostOccupantMessage(unsigned id, unsigned x)
{
    Base_005E9010(id, x);
    if (id == kSC4MessageInsertOccupant || id == kSC4MessageRemoveOccupant) {
        if (DAT_00b23194 == 0)
            DAT_00b23194 = DAT_00b43ccc;
        void *m = G230J_New_009133DA(0x2c);
        {
            G230J_O *o = m ? ((G230J_M *)m)->Ctor_009134D6() : 0;
            if (o) o->AddRef();
            o->M14(id == kSC4MessageInsertOccupant ? kSC4MessageInsertUndergroundOccupant : kSC4MessageRemoveUndergroundOccupant);
            o->M30((G230J_X*)(G230J_D*)((char*)this - 4));
            o->M84((G230J_X*)(G230J_D*)((char*)this - 4));
            o->M40(Q80(4));
            o->M54(GetV());
            o->M68(x);
            DAT_00b23194->M10(o, 0);
            o->Release();
        }
    }
}
#pragma code_seg()





