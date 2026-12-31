void RZSTLFree(void *block);
struct G66B_00778BF0 {
    void* p;
    void Base_778ab0();
    void F();
};
#pragma code_seg(".text$00778BF0")
void G66B_00778BF0::F() {
    Base_778ab0();
    if (p) RZSTLFree(p);
}
#pragma code_seg()
