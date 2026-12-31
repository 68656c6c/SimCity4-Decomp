void RZSTLFree(void *block);
struct G187N_00705D10 { int a; G187N_00705D10* parent; G187N_00705D10* left; G187N_00705D10* right; };
struct G187Map_00704990_00705D10 {
    G187N_00705D10* head; unsigned size;
    void Erase(G187N_00705D10* n);
    void Clear() {
        if (size != 0) {
            Erase(head->parent);
            head->left = head;
            head->parent = 0;
            head->right = head;
            size = 0;
        }
    }
};
struct G187W_00705D10 {
    char unknown_0x00[0x18];
    G187Map_00704990_00705D10 map;
    char pad_0x20[0x70 - 0x20];
    void* p70; char pad_0x74[0x7c - 0x74];
    void* p7c; char pad_0x80[0x88 - 0x80];
    void* p88; char pad_0x8c[0x94 - 0x8c];
    void* p94;
    void Fn();
};
#pragma code_seg(".text$00705D10")
void G187W_00705D10::Fn()
{
    if (p94) RZSTLFree(p94);
    if (p88) RZSTLFree(p88);
    if (p7c) RZSTLFree(p7c);
    if (p70) RZSTLFree(p70);
    map.Clear();
    if (map.head) RZSTLFree(map.head);
}
#pragma code_seg()
