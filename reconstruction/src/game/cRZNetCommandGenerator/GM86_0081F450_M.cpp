struct M86_0081F450 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual unsigned vfn_0x10(); };
struct L86_0081F450 { unsigned Count(); void Trim(); };
struct P86_0081F450 { void F_0081F320(); void F_0081E930(); };
struct C86_0081F450 { char unknown_0x00[0x6c]; L86_0081F450 l; bool DoMessage(M86_0081F450 *m); };
#pragma code_seg(".text$0081F450")
bool C86_0081F450::DoMessage(M86_0081F450 *m)
{
    if (m->vfn_0x10() == 0xbbd947b) {
        if (l.Count() > 0xfa) {
            l.Trim();
            ((P86_0081F450*)((char*)this - 4))->F_0081F320();
        }
        ((P86_0081F450*)((char*)this - 4))->F_0081E930();
    }
    return true;
}
#pragma code_seg()
