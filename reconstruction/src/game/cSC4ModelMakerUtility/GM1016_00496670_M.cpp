struct U49 {
    virtual bool QI(unsigned, void **); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual int F1c(); virtual void vfn_0x20(); virtual int F24(); virtual int F28(); virtual int F2c(); virtual int F30(); virtual void vfn_0x34(); virtual int F38();
};
#pragma code_seg(".text$00496670")
void __cdecl GetOccupantOrientationAndState(U49 *o, int *state, int *orient)
{
    *state = 0;
    *orient = 0;
    U49 *p1;
    if (o->QI(0x87dda3a9, (void **)&p1)) {
        *orient = p1->F38();
        p1->Release();
        return;
    }
    U49 *p2;
    if (o->QI(0xe9793a65, (void **)&p2)) {
        *orient = p2->F24();
        *state = p2->F30();
        p2->Release();
        return;
    }
    U49 *p3;
    if (o->QI(0xc83dd057, (void **)&p3)) {
        *orient = p3->F30();
        *state = p3->F28();
        p3->Release();
        return;
    }
    U49 *p4;
    if (o->QI(0x2a15f262, (void **)&p4)) {
        *orient = p4->F1c();
        p4->Release();
        return;
    }
    U49 *p5;
    if (o->QI(0xc8fce101, (void **)&p5)) {
        *orient = p5->F2c();
        p5->Release();
    }
}
#pragma code_seg()





