#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct IAlloc { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void* Alloc(unsigned n); virtual void Free(void* p); };
struct ISvcMgr {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char Get(unsigned a, unsigned b, void* out); };
ISvcMgr* FUN_008793ec();
struct ARC { IAlloc* p; void Release(); };
extern IAlloc* g_b207e4;
__forceinline IAlloc* GetAlloc()
{
  if (!g_b207e4) {
    ARC t;
    t.p = 0;
    ISvcMgr* m = FUN_008793ec();
    if (m) m->Get(0x3ae4bea3, 0x3ae4beab, &t);
    g_b207e4 = t.p;
    t.Release();
  }
  return g_b207e4;
}
struct IVeh { V4 V4 V4 V1 virtual void Act(int); V16 V16 V4 V4 V4 V1 virtual int State(); };
struct IObj { virtual char QI(unsigned id, void* out); virtual void vfn_0x04(); virtual void Release(); };
struct Node { Node* next; Node* prev; IObj* data; };
struct List { Node* head; void Dtor(); };
struct IGrid { V16 V16 V4 V1 virtual char Find(List* l, float* a, float* b, unsigned t, int n); V4 V4 V1 V1 virtual void Done(List* l); };
extern IGrid* g_b43d0c;
extern float g_b09aa4;
#include "cRZRandom.h"

extern cRZRandomSuper g_b21d78;
struct Stop { char _p[0x10]; float t; };
struct Auto {
  V16 V4 V4 V4 V1 V1 V1 virtual char HasFlag(int f);
  V16 V4 V1 virtual void Retarget();
  char _p4[0x3c];
  float m40;
  float m44;
  float m48;
  char _p4c[0x6c];
  Stop** mb8;
  char DoStopAtStationTick(float dt);
  char Tick(float dt);
};
#pragma code_seg(".text$00524180")
char Auto::Tick(float dt)
{
    if (!HasFlag(0x20) && !HasFlag(4))
    {
        DoStopAtStationTick(dt);
        return 1;
    }
    Stop* s = mb8[-1];
    if (s->t > dt)
    {
        s->t -= dt;
        if (g_b21d78.RandomUint32Uniform() < 0x7fffffff)
        {
            char found = 0;
            List lst;
            lst.head = 0;
            Node* n0 = (Node*)GetAlloc()->Alloc(0xc);
            n0->next = n0;
            n0->prev = n0;
            lst.head = n0;
            IGrid* g = g_b43d0c;
            float a[3];
            float b[3];
            a[0] = m40 - g_b09aa4;
            a[1] = -3.4028235e38f;
            a[2] = m48 - g_b09aa4;
            b[0] = g_b09aa4 + m40;
            b[1] = 3.4028235e38f;
            b[2] = g_b09aa4 + m48;
            if (g->Find(&lst, a, b, 0x496e5783, -1))
            {
                IVeh* v = 0;
                Node* n = lst.head->next;
                if (n != lst.head)
                {
                    do
                    {
                        if (found)
                        {
                            break;
                        }
                        if (n->data->QI(0xa9b40f05, &v))
                        {
                            if (v->State() == 4)
                            {
                                v->Act(0);
                                found = 1;
                            }
                            n->data->Release();
                        }
                        n = n->next;
                    }
                    while (n != lst.head);
                }
                g->Done(&lst);
                if (found)
                {
                    goto done;
                }
            }
            Retarget();
            done:
            lst.Dtor();
        }
        return 1;
    }
    else
    {
        return DoStopAtStationTick(dt);
    }
}
#pragma code_seg()




