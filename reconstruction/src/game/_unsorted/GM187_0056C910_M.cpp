struct G187I_0056C910 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void Release(); };
void RZSTLFree(void *block);
struct G187Ptr_0056C910 { G187I_0056C910* p; void Rel() { if (p) p->Release(); } };
struct G187Q_0056C910 {
    int pad; G187Ptr_0056C910 a; G187Ptr_0056C910 b;
};
#pragma code_seg(".text$0056C910")
void __stdcall G187Fn_0056C910(G187Q_0056C910* q)
{
    q->b.Rel();
    q->a.Rel();
    if (q) RZSTLFree(q);
}
#pragma code_seg()
