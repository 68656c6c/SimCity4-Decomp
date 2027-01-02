#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct H8Pt { int x, y, z; };
struct H8Unk { virtual bool QI(unsigned long, void**); virtual unsigned long AddRef(); virtual unsigned long Release(); };
struct H8Occ : H8Unk {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual void GetPos(H8Pt*); };
struct H8Grid { V64 V16 V4 V4 V4 V1 V1 V1 virtual bool ToCell(int, int, int*, int*); };
extern H8Grid* DAT_00b43cec;
struct H8Node { H8Node* next; H8Node* prev; H8Occ* data; };
struct H8It { H8Node* n; __forceinline H8It(H8Node* x) : n(x) {} __forceinline H8It(const H8It& o) : n(o.n) {} };
struct H8List { H8Node* head; H8It erase(H8It); };
struct H8Pair { int a, b; };
struct H8Cfg { int p[3]; int mc; };
struct H8Q { V16 V16 V4 V4 virtual bool Query(H8List*, H8Pair*, H8Pair*, H8Cfg*, int); };
struct H8Obj { char p[0x14]; H8Q* m14; int m18; H8Cfg* m1c; bool GetStreetProps(H8List*, int, int); };
#pragma code_seg(".text$004A3150")
bool H8Obj::GetStreetProps(H8List* lst, int a2, int a3)
{
  if (!m14) goto done;
  {
    H8Pair p2 = { a2, a3 };
    H8Pair p1 = { a2, a3 };
    m1c->mc = 4;
    if (m14->Query(lst, &p2, &p1, m1c, -1)) {
      H8Node* head = lst->head;
      H8Node* n = head->next;
      H8Grid* g = DAT_00b43cec;
      while (n != head) {
        H8Occ* o = n->data;
        H8Pt pt;
        o->GetPos(&pt);
        int cx, cz;
        g->ToCell(pt.x, pt.z, &cx, &cz);
        if (a2 == cx && a3 == cz) {
          n = n->next;
        } else {
          o->Release();
          n = lst->erase(H8It(n)).n;
        }
      }
    }
  }
done:
  return false;
}
#pragma code_seg()








