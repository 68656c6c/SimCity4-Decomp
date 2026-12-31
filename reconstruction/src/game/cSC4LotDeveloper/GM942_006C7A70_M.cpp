#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Qy {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual char f22(int); };
struct Bd { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Qy* f3(); };
struct Lot {
  V1 V1 virtual void f2();
  V16 V4 V1 V1 virtual int f25();
  V4 V1 V1 V1 virtual int f33();
  V4 V4 V4 virtual int f46(int);
  V1 virtual Bd* f48();
};
struct Node { Node* next; Node* prev; Lot* val; };
struct List { Node* head; void FUN_00473ec0(); };
struct R24 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
  virtual void f7(List*,int,int,int,int,int);
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void f10(int*,List*,int);
};
struct R18 { V16 V16 V4 V1 V1 V1 virtual int* f39(int); };
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct cSC4LotDeveloper_006C7A70 {
  char a[0x18]; R18* m18; char b[8]; R24* m24;
  char NeedsAnchorBuilding(int* r, int zone);
};
#pragma code_seg(".text$006C7A70")
char cSC4LotDeveloper_006C7A70::NeedsAnchorBuilding(int* r, int zone)
{
  if (zone >= 6 && zone <= 8) {
    List L;
    Node* n;
    Node* it;
    L.head = 0;
    n = (Node*)RZSTLAlloc(12);
    n->next = n;
    n->prev = n;
    L.head = n;
    m24->f7(&L,r[0],r[1],r[2],r[3],0);
    it = L.head->next;
    if (it != L.head) do {
      Bd* b = it->val->f48();
      if (b && b->f3()->f22(0x3000)) goto found;
      it = it->next;
    } while (it != L.head);
    L.FUN_00473ec0();
    m24->f10(r,&L,1);
    m24->f10(r,&L,2);
    m24->f10(r,&L,4);
    m24->f10(r,&L,8);
    it = L.head->next;
    if (it != L.head) do {
      Lot* o = it->val;
      int k = o->f46(1);
      if (k) {
        if (o->f33() > 1 || o->f25()) {
          if (*m18->f39(k) == zone) goto bad;
        }
      }
      it = it->next;
    } while (it != L.head);
    {
      Node* c = L.head->next;
      if (c != L.head) do {
        Node* t = c;
        c = c->next;
        Lot* v = t->val;
        if (v) v->f2();
        RZSTLFree(t);
      } while (c != L.head);
      L.head->next = L.head;
      L.head->prev = L.head;
      RZSTLFree(L.head);
    }
    return 1;
found:
    L.FUN_00473ec0();
    if (L.head) RZSTLFree(L.head);
    return 1;
bad:
    L.FUN_00473ec0();
    if (L.head) RZSTLFree(L.head);
    return 0;
  }
  return 0;
}
#pragma code_seg()





