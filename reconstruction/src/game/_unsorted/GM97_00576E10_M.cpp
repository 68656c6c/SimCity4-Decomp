typedef unsigned int u32;
struct G97B_00576E10 { virtual void v0(); virtual u32 AddRef(); char pad_0x4[0x24-4]; int sub; bool QueryInterface(u32 id, void **out); bool Base(u32 id, void **out); };
#pragma code_seg(".text$00576E10")
bool G97B_00576E10::QueryInterface(u32 id, void **out)
{
    *out = 0;
    if (id == 0xca7b3f3c) {
        void *p = this ? (char*)this + 0x24 : 0;
        *out = p;
        if (p) { AddRef(); return true; }
    }
    return Base(id, out);
}
#pragma code_seg()
