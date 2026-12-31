struct US397a {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void ca(); virtual void cb(); virtual void cc(); virtual void cd();
    virtual void da(); virtual void db(); virtual void dc(); virtual void dd();
    virtual void ea(); virtual void eb(); virtual void ec(); virtual void ed();
    virtual void f1(); virtual void f2();
    virtual unsigned short g(unsigned, unsigned); };
struct FS397a {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void ca(); virtual void cb(); virtual void cc(); virtual void cd();
    virtual void da(); virtual void db(); virtual void dc(); virtual void dd();
    virtual void ea(); virtual void eb(); virtual void ec(); virtual void ed();
    virtual void f1(); virtual void f2();
    virtual float g(unsigned, unsigned); };
struct WS397a {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void ca(); virtual void cb(); virtual void cc(); virtual void cd();
    virtual unsigned w(); virtual unsigned h();
    virtual void ea(); virtual void eb(); virtual void ec(); virtual void ed();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual float g(unsigned, unsigned); };
struct cSC4ResidentialSimulator_006F7720 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void ca(); virtual void cb(); virtual void cc(); virtual void cd();
    virtual void da(); virtual void db(); virtual void dc(); virtual void dd();
    virtual int cnt();
    char unknown_0x04[0x44]; US397a *a1; US397a *a2; US397a *a3; char unknown_0x54[0x28]; WS397a *w; FS397a *b2; FS397a *b3;
    float GetGlobalEQ();
};
#pragma code_seg(".text$006F7720")
float cSC4ResidentialSimulator_006F7720::GetGlobalEQ()
{
    if (cnt() == 0)
    {
        return 0.0f;
    }
    else
    {
        int wc = w->w();
        unsigned hc = w->h();
        float total = 0.0f;
        for (unsigned x = 0; x < wc; x++)
        {
            unsigned y = 0;
            while (y < hc)
            {
                US397a *pa3 = a3;
                FS397a *pb3 = b3;
                US397a *pa2 = a2;
                FS397a *pb2 = b2;
                US397a *pa1 = a1;
                WS397a *pw = w;
                float t2 = pb2->g(x, y) * (float)(int)pa2->g(x, y) + (pw->g(x, y) * (float)(int)pa1->g(x, y));
                total = pb3->g(x, y) * (float)(int)pa3->g(x, y) + t2 + total;
                y++;
            }
        }
        return total / (float)cnt();
    }
}
#pragma code_seg()
