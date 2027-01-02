extern "C" void* __cdecl memmove(void*, const void*, unsigned int);
extern "C" double __cdecl floor(double);
__forceinline void* CopyTriv_82E8A0_0082E8A0(const void* first, const void* last, void* result)
{
    return (last == first) ? result
        : (char*)memmove(result, first, (const char*)last - (const char*)first) + ((const char*)last - (const char*)first);
}
struct R28_82E8A0_0082E8A0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void Draw(unsigned int* p, unsigned int n); };
struct UVec_82E8A0_0082E8A0 {
    unsigned int* b; unsigned int* e; unsigned int* c;
    __forceinline void erase(unsigned int* first, unsigned int* last) { e = (unsigned int*)CopyTriv_82E8A0_0082E8A0(last, e, first); }
    __forceinline void clear() { erase(b, e); }
    bool empty() const { return b == e; }
    unsigned size() const { return e - b; }
    unsigned int *begin() { return b; }
};
struct TS_0082E8A0_0082E8A0 {
    char unknown_0x00[0x28];
    R28_82E8A0_0082E8A0* r;
    char pad_0x2c[0xb8 - 0x2c];
    UVec_82E8A0_0082E8A0 v;
    void RasterizeLineFixedPt_0082E8A0(int x0, int y0, int x1, int y1);
    void RasterizeLine(float* p, int count);
};
#pragma code_seg(".text$0082E8A0")
void TS_0082E8A0_0082E8A0::RasterizeLine(float* p, int count)
{
    int n = count >> 1;
    v.clear();
    for (int i = 0; i < n; i++)
    {
        int x0 = (int)floor(p[0] * 256.0 + 0.5);
        int y0 = (int)floor(p[1] * 256.0 + 0.5);
        int x1 = (int)floor(p[2] * 256.0 + 0.5);
        int y1 = (int)floor(p[3] * 256.0 + 0.5);
        p += 4;
        RasterizeLineFixedPt_0082E8A0(x0, y0, x1, y1);
    }
    if (!v.empty())
        r->Draw(v.begin(), v.size() >> 1);
}
#pragma code_seg()
