#include <vector>
#define V1_006AF150(n) virtual void v##n();
struct ISim_006AF150 {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual bool IsPaused(); };
struct IMsg_006AF150
{
    virtual bool QueryInterface(unsigned long, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void v0c(); virtual void v10();
    virtual void Set(int x, int z, bool flag, int a, int b);
    virtual void v18(); virtual void v1c(); virtual void v20();
    virtual void SetKind(int k);
};
struct IObj_006AF150 {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18();
    virtual unsigned long GetID(unsigned long id); };
struct ICity_006AF150
{
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c();
    virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01c();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04c();
    virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c();
    virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07c();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c();
    virtual void v0a0(); virtual void v0a4(); virtual void v0a8(); virtual void v0ac();
    virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc();
    virtual void v0d0(); virtual void v0d4(); virtual void v0d8(); virtual void v0dc();
    virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10c();
    virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual IObj_006AF150 *GetA();
    virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130();
    virtual void v134(); virtual void v138(); virtual void v13c(); virtual void v140();
    virtual void v144();
    virtual ISim_006AF150 *GetSim();
};
struct IVec_006AF150 {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void GetPosition(float *v); };
struct IB_006AF150 { virtual void v00(); virtual void v04(); virtual void v08(); virtual IVec_006AF150 *Get(); };
struct IC_006AF150
{
    V1_006AF150(00) V1_006AF150(04) V1_006AF150(08) V1_006AF150(0c) V1_006AF150(10) V1_006AF150(14) V1_006AF150(18) V1_006AF150(1c) V1_006AF150(20) V1_006AF150(24) V1_006AF150(28) V1_006AF150(2c) V1_006AF150(30) V1_006AF150(34) V1_006AF150(38) V1_006AF150(3c)
    V1_006AF150(40) V1_006AF150(44) V1_006AF150(48) V1_006AF150(4c) V1_006AF150(50) V1_006AF150(54) V1_006AF150(58) V1_006AF150(5c) V1_006AF150(60) V1_006AF150(64) V1_006AF150(68) V1_006AF150(6c) V1_006AF150(70) V1_006AF150(74) V1_006AF150(78) V1_006AF150(7c)
    V1_006AF150(80) V1_006AF150(84) V1_006AF150(88) V1_006AF150(8c) V1_006AF150(90) V1_006AF150(94) V1_006AF150(98) V1_006AF150(9c) V1_006AF150(a0) V1_006AF150(a4) V1_006AF150(a8) V1_006AF150(ac) V1_006AF150(b0) V1_006AF150(b4) V1_006AF150(b8) V1_006AF150(bc)
    virtual IB_006AF150 *Get();
};
struct IApp_006AF150 {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual IC_006AF150 *Get(); };
struct ITerr_006AF150
{
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c();
    virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01c();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04c();
    virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c();
    virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07c();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c();
    virtual void v0a0(); virtual void v0a4(); virtual void v0a8(); virtual void v0ac();
    virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc();
    virtual void v0d0(); virtual void v0d4(); virtual void v0d8(); virtual void v0dc();
    virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10c();
    virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void vfn_0x120(); virtual void v124(); virtual void v128(); virtual void v12c();
    virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13c();
    virtual void v140(); virtual void v144(); virtual void vfn_0x148(); virtual void vfn_0x14c();
    virtual void vfn_0x150(); virtual void vfn_0x154(); virtual void vfn_0x158(); virtual void vfn_0x15c();
    virtual void vfn_0x160(); virtual void vfn_0x164(); virtual void vfn_0x168(); virtual void vfn_0x16c();
    virtual void vfn_0x170(); virtual void vfn_0x174(); virtual void vfn_0x178();
    virtual void PositionToCell(float x, float z, int *cx, int *cz);
};
struct IGrid_006AF150 {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24();
    virtual int CellSize(); };
class cRZRandom_006AF150 { public: double RandomDoubleRangeUniform(double lo, double hi); char pad; };
struct Curve_006AF150 { float Eval(float x); };
struct Node_006AF150 { Node_006AF150 *next; Node_006AF150 *prev; int x; int z; int val; };
struct NodeList_006AF150 { Node_006AF150 *head; unsigned size(); };
struct RandIter_006AF150
{
    char state;
    bool mode;
    bool shuffle;
    std::vector<int> order;
    unsigned count;
    int cur;
    long r;
    int step;
    RandIter_006AF150() : state(1), cur(0), r(0), step(1) {}
    void Start(unsigned n) { count = n; mode = false; shuffle = true; Init(1); }
    void Init(int seed);
    bool Next(unsigned *out);
};
int __cdecl MakeMessage_006AF150(IMsg_006AF150 **o, unsigned long src, unsigned long iid, int z);
extern ICity_006AF150 *gCity_006AF150;
extern IApp_006AF150 *gApp_006AF150;
struct Acc_006AF150
{
    char _0[0x18];
    cRZRandom_006AF150 rnd;
    char _19[0x34 - 0x19];
    ITerr_006AF150 *terr;
    char _38[0x58 - 0x38];
    IGrid_006AF150 *grid;
    char _5c[0x7c - 0x5c];
    NodeList_006AF150 list;
    char _80[0xa4 - 0x80];
    float thresh;
    Curve_006AF150 *curve;
    void Update();
};
#pragma code_seg(".text$006AF150")
void Acc_006AF150::Update()
{
    ISim_006AF150 *sim = gCity_006AF150->GetSim();
    if (sim && sim->IsPaused())
        return;
    float v = (float)rnd.RandomDoubleRangeUniform(0.0, 100.0);
    bool found = false;
    bool flag = true;
    int x = 0;
    int z = 0;
    if (v < thresh)
    {
        IC_006AF150 *c = gApp_006AF150->Get();
        if (c)
        {
            IB_006AF150 *b = c->Get();
            if (b)
            {
                float pos[3];
                b->Get()->GetPosition(pos);
                terr->PositionToCell(pos[0], pos[2], &x, &z);
                flag = true;
                goto send;
            }
        }
    }
    if (list.head->next == list.head)
        return;
    if (!curve)
        return;
    {
        RandIter_006AF150 it;
        it.Start(list.size());
        unsigned idx;
        while (it.Next(&idx) && !found)
        {
            Node_006AF150 *n = list.head->next;
            if (idx > 0)
            {
                unsigned k = idx;
                for (unsigned j = k; j; j--)
                {
                    n = n->next;
                    k--;
                }
                idx = k;
            }
            if (curve->Eval((float)n->val) > v)
            {
                int sz = grid->CellSize();
                int half = sz / 2;
                x = n->x * sz + half;
                z = n->z * sz + half;
                found = true;
                flag = false;
            }
        }
    }
    if (!found)
        return;
send:
    IObj_006AF150 *obj = gCity_006AF150->GetA();
    if (obj)
    {
        unsigned long id = obj->GetID(0x621cda33);
        IMsg_006AF150 *m;
        {
            IMsg_006AF150 *tmp;
            MakeMessage_006AF150(&tmp, id, 0x49b43f57, 0);
            m = tmp;
        }
        m->Set(x, z, flag, 0, 0);
        m->SetKind(5);
        m->Release();
    }
}
#pragma code_seg()
