void RZSTLFree(void *block);
struct Vec121_00724BF0 {
    void **first, **last;
    unsigned size() const { return last - first; }
    void *&operator[](unsigned i) { return first[i]; }
};
struct C121_00724BF0 {
    char unknown_0x00[0x301c];
    Vec121_00724BF0 v;
    void Destroy();
};
#pragma code_seg(".text$00724BF0")
void C121_00724BF0::Destroy()
{
    for (unsigned i = 0; i < v.size(); i++) {
        void *p = v[i];
        if (p)
            operator delete(p);
    }
    if (v.first)
        RZSTLFree(v.first);
}
#pragma code_seg()
