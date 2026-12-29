template<class T> inline void Swap54_007754B0(T &a, T &b) { T t = a; a = b; b = t; }
//@@block 007754B0
#define WP_(a,b) a##b
#define WP(a,b) WP_(a,b)
#define W1 virtual void WP(wslot,__COUNTER__)();
#define W4 W1 W1 W1 W1
#define W16 W4 W4 W4 W4
struct cIGZString_54B0_007754B0;
struct Collator_54B0_007754B0 { W16 W4 W1 W1 virtual int Compare(const cIGZString_54B0_007754B0 *, const cIGZString_54B0_007754B0 *, int); };
struct cIGZLanguageManager_54B0_007754B0 { W16 W16 W4 W1 W1 virtual Collator_54B0_007754B0 *GetCollator(int); };
struct cIGZCOM_54B0_007754B0 { W4 W1 virtual bool GetSystemService(unsigned int, unsigned int, void **); };
cIGZCOM_54B0_007754B0 *RZGetFramework_54B0_007754B0();
struct cRZSysServPtr_54B0_007754B0 {
    cIGZLanguageManager_54B0_007754B0 *p;
    __forceinline cRZSysServPtr_54B0_007754B0() : p(0) {
        cIGZCOM_54B0_007754B0 *c = RZGetFramework_54B0_007754B0();
        if (c)
            c->GetSystemService(0x441e5070, 0x54b7d5, (void **)&p);
    }
    ~cRZSysServPtr_54B0_007754B0();
    cIGZLanguageManager_54B0_007754B0 *operator->() const { return p; }
};
struct Sim_54B0_007754B0 { char pad_0xad[0x18]; char name[0x30 - 0x18]; };
struct cSC4PickSimWinProc_007754B0 {
    char pad_0xad[0x13];
    int *order;
    char pad_0x18[0x3c - 0x18];
    int setup;
    int count;
    char pad_0x44[0x50 - 0x44];
    Sim_54B0_007754B0 *sims;
    void SetupPickSims_007754B0(int);
    void SortByName(bool ascending);
};
#pragma code_seg(".text$007754B0")
void cSC4PickSimWinProc_007754B0::SortByName(bool ascending)
{
    cRZSysServPtr_54B0_007754B0 lm;
    Collator_54B0_007754B0 *col = lm->GetCollator(0);
    for (int n = count; n > 0; n--)
    {
        for (int i = 1; i < n; i++)
        {
            Sim_54B0_007754B0 * c_86 = sims;
            int r = col->Compare((const cIGZString_54B0_007754B0 *)c_86[order[i]].name, (const cIGZString_54B0_007754B0 *)c_86[order[i - 1]].name, 0);
            if (!(ascending && r >= 0 || !ascending && r <= 0)) // KEEP-WORSE
            {
                Swap54_007754B0(order[i], order[i - 1]);
            }
        }
    }
    SetupPickSims_007754B0(setup);
}
#pragma code_seg()




// submitted: wave1-d; model claude-opus-5-5
