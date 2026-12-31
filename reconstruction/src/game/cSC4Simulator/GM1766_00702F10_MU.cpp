struct Msg702_00702F10 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(unsigned t);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void Set2c(int t);
        virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
        virtual void Set40(int z);
        virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
        virtual void Set54(int v);
    Msg702_00702F10(); // 0x9134D6
    static void *operator new(unsigned n); // 0x9133DA
    char unknown_0x04[0x28];
};
struct Tgt702_00702F10 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Send(Msg702_00702F10 *m); };
struct Node702_00702F10 { int color; Node702_00702F10 *parent; Node702_00702F10 *left; Node702_00702F10 *right; Tgt702_00702F10 *key; bool on; };
struct Map702_00702F10 { Node702_00702F10 *head; int count; int cmp; int size() const { return count; } Node702_00702F10 *end() const { return head; } Node702_00702F10 *begin() const { return head->left; } };
struct Clk702_00702F10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual int Now(); };
__forceinline Node702_00702F10 *nx702_00702F10(Node702_00702F10 *n) {
    if (n->right != 0) {
        n = n->right;
        while (n->left != 0) n = n->left;
    } else {
        Node702_00702F10 *y = n->parent;
        while (n == y->right) { n = y; y = y->parent; }
        if (n->right != y) n = y;
    }
    return n;
}
struct It702_00702F10 {
    Node702_00702F10 *_M_node;
    void _M_increment() {
        if (_M_node->right != 0) {
            _M_node = _M_node->right;
            while (_M_node->left != 0) _M_node = _M_node->left;
        } else {
            Node702_00702F10 *y = _M_node->parent;
            while (_M_node == y->right) { _M_node = y; y = y->parent; }
            if (_M_node->right != y) _M_node = y;
        }
    }
    It702_00702F10 operator++(int) { It702_00702F10 tmp = *this; _M_increment(); return tmp; }
};
__forceinline void inc702_00702F10(Node702_00702F10 *&p) {
    Node702_00702F10 *n = p;
    if (n->right != 0) {
        n = n->right;
        while (n->left != 0) n = n->left;
    } else {
        Node702_00702F10 *y = n->parent;
        while (n == y->right) { n = y; y = y->parent; }
        if (n->right != y) n = y;
    }
    p = n;
}
struct Sim702_00702F10 {
    char unknown_0x00[0xb0]; int vals[(0xf0 - 0xb0) / 4]; Clk702_00702F10 clk; char pad_0xf4[0x114 - 0xf4];
    Map702_00702F10 maps[(0x1b0 - 0x114) / 12];
    Node702_00702F10 *its[8];
    void F(int k);
};
#pragma code_seg(".text$00702F10")
void Sim702_00702F10::F(int k)
{
    if (maps[k].size() != 0)
    {
        int t = clk.Now();
        Node702_00702F10 *e = maps[k].end();
        while (its[k] != e)
        {
            Node702_00702F10 *n = its[k];
            inc702_00702F10(its[k]);
            if (n->on)
            {
                bool r;
                do
                {
                    int v = vals[k];
                    Tgt702_00702F10 *d = n->key;
                    Msg702_00702F10 *msg = new Msg702_00702F10;
                    msg->AddRef();
                    msg->SetType(k + 0x66956810);
                    msg->Set2c(t);
                    msg->Set40(0);
                    msg->Set54(v);
                    r = d->Send(msg);
                    msg->Release();
                } while (!r);
            }
        }
        if (maps[k].size() != 0)
            its[k] = maps[k].begin();
    }
}
#pragma code_seg()
