// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
template <class T> struct W_prmw_006C1430 { T v; W_prmw_006C1430() {} W_prmw_006C1430(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_006C1430 &operator=(T x) { v = x; return *this; } };
// ---- end generated types ----
//@@block 006C1430
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
void* FUN_0090cf54_006C1430(unsigned n);
long FUN_0090cf63_006C1430(void* p);
struct Pct6C1_006C1430 { float f; };
extern Pct6C1_006C1430 DAT_00b49114_006C1430;
struct Node6C1_006C1430 { char color; char p[3]; Node6C1_006C1430* parent; Node6C1_006C1430* left; Node6C1_006C1430* right; W_prmw_006C1430<int> k; int v; };
struct It6C1_006C1430 { Node6C1_006C1430* n; };
struct Map6C1_006C1430
{
    Node6C1_006C1430* head; int count;
    It6C1_006C1430* FUN_00497520(It6C1_006C1430* out, const unsigned* key);
    Pct6C1_006C1430* FUN_006b58c0(const unsigned* key);
    void FUN_004c56f0(Node6C1_006C1430* n); int _pad_prm[1]; };
struct Occ6C1_006C1430 { int key; int count; };
struct Mgr6C1_006C1430 { V16 V4 V4 V4 V1 V1 virtual unsigned Slot30(int a, int b); V4 V4 virtual Occ6C1_006C1430* Slot39(int a); };
extern Mgr6C1_006C1430* DAT_00b43d68_006C1430;
struct Lot6C1_006C1430
{
    V16 V16 V4 V4 V4 V1 V1 virtual int Slot46(int a); V4 V4 V4 V1 V1 V1 virtual void Slot62(Map6C1_006C1430* m);
    char pad_u1[0x7e];
    unsigned char b82;
    void FUN_006c1430();
};
#pragma code_seg(".text$006C1430")
void Lot6C1_006C1430::FUN_006c1430()
{
    It6C1_006C1430 c_108;
    {
        It6C1_006C1430 it;
        {
            int occ = Slot46(0);
            if (occ)
            {
                {
                    Mgr6C1_006C1430* mgr = DAT_00b43d68_006C1430;
                    {
                        Occ6C1_006C1430* o = mgr->Slot39(occ);
                        if (o->key)
                        {
                            Map6C1_006C1430 map;
                            Node6C1_006C1430* *ps_head = &map.head;
                            *ps_head = 0;
                            Node6C1_006C1430* c_285 = map.head;
                            map.head = (Node6C1_006C1430*)FUN_0090cf54_006C1430(0x18);
                            {
                                int *ps_count = &map.count;
                                *ps_count = 0;
                            }
                            char *ps_color = &map.head->color;
                            *ps_color = 0;
                            {
                                map.head->parent = 0;
                            }
                            {
                                Node6C1_006C1430* c_126 = map.head;
                                Node6C1_006C1430* c_230 = c_126->left;
                                c_126->left = c_126;
                            }
                            map.head->right = map.head;
                            Slot62(&map);
                            if (b82 == 0)
                            {
                                unsigned char c_314 = b82;
                                b82 = *(unsigned char*)&o->count;
                            }
                            else
                            {
                                unsigned key0 = mgr->Slot30(o->key, b82);
                                {
                                    It6C1_006C1430 it0;
                                    {
                                        It6C1_006C1430 c_378;
                                        c_378 = it0;
                                    }
                                    {
                                        {
                                            Map6C1_006C1430 c_98 = map;
                                            map.FUN_00497520((&it0), &key0);
                                        }
                                        {
                                            Map6C1_006C1430 c_298;
                                            c_298 = map;
                                        }
                                        Map6C1_006C1430 c_335 = map;
                                    }
                                    if (it0.n == map.head)
                                    {
                                        b82 = *(unsigned char*)&o->count;
                                    }
                                }
                            }
                            {
                                Pct6C1_006C1430 best;
                                best = DAT_00b49114_006C1430;
                                {
                                    int i = o->count;
                                    if (1 <= i)
                                    {
                                        do
                                        {
                                            {
                                                unsigned x = mgr->Slot30(o->key, i);
                                                {
                                                    unsigned key = x;
                                                    c_108 = it;
                                                    map.FUN_00497520(&it, &key);
                                                }
                                                if (it.n != map.head)
                                                {
                                                    unsigned key2 = x;
                                                    {
                                                        Pct6C1_006C1430 v = *map.FUN_006b58c0(&key2);
                                                        if (v.f > best.f)
                                                        {
                                                            best = v;
                                                            b82 = (unsigned char)i;
                                                        }
                                                    }
                                                }
                                            }
                                            i--;
                                        }
                                        while (1 <= i);
                                    }
                                }
                            }
                            if (map.count != 0)
                            {
                                map.FUN_004c56f0(map.head->parent);
                                map.head->left = map.head;
                                map.head->parent = 0;
                                map.head->right = map.head;
                                map.count = 0;
                            }
                            if (0 != map.head)
                            {
                                FUN_0090cf63_006C1430(map.head);
                            }
                        }
                    }
                }
                return;
            }
        }
    }
    b82 = 0;
}
#pragma code_seg()


