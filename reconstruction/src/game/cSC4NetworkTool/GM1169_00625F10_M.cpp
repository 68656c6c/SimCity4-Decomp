struct C8Obj {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void v17(int a, int b); };
struct C8Node { int color; C8Node* parent; C8Node* left; C8Node* right; C8Obj* o; };
struct C8Map { C8Node* head; unsigned size; void Erase_004676A0(C8Node* n);
    __forceinline void Clear() {
        if (size) {
            Erase_004676A0(head->parent);
            head->left = head;
            head->parent = 0;
            head->right = head;
            size = 0;
        }
    }
};
extern char DAT_00a86364[];
struct C8Sub {
    void* vt;
    unsigned n;
    int pad[2];
    void** p;
    __forceinline void Destroy()
    {
        vt = DAT_00a86364;
        if (p) {
            for (unsigned i = 0; i < n; i++) ::operator delete(p[i]);
            ::operator delete(p);
        }
    }
};
struct C8Arr { int pad[4]; C8Sub s; static void operator delete(void* p) { ::operator delete(p); } };
struct C8 {
    char pad[0x210];
    C8Arr* a;
    C8Map m;
    void F00625F10();
};
#pragma code_seg(".text$00625F10")
void C8::F00625F10()
{
    for (C8Node* it = m.head->left; it != m.head; ) {
        it->o->v17(0, 0);
        C8Node* x = it;
        if (x->right) {
            x = x->right;
            while (x->left) x = x->left;
        } else {
            C8Node* y = x->parent;
            while (x == y->right) { x = y; y = y->parent; }
            if (x->right != y) x = y;
        }
        it = x;
    }
    m.Clear();
    C8Arr* a2 = a;
    if (a2) {
        a2->s.Destroy();
        ::operator delete(a2);
        a = 0;
    }
}
#pragma code_seg()








