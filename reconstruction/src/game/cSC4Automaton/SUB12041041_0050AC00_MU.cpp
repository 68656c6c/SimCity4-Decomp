#pragma code_seg(".text$0050AC00")
struct S {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void s5(bool); virtual void vfn_0x18(); virtual void s7(int); virtual void vfn_0x20(); virtual void s9(int); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void s12(int); };
struct G_0050AC00 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual char s12(int); };
struct Item_0050AC00 { virtual void vfn_0x00(); virtual void s1(S*); int x4; };
struct Q_0050AC00 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct Obj_0050AC00 { virtual char QI(unsigned, void*); virtual void AddRef(); virtual void Release(); };
struct T3 { int a, b, c; };
struct Node_0050AC00 { Node_0050AC00* next; Node_0050AC00* prev; Obj_0050AC00* val; };
struct Auto_0050AC00 {
    char unknown_0x00[0x38];
    char x38[0xc]; char x44[0xc]; char x50[0x24];
    int x74, x78, x7c, x80; char unknown_0x84[4];
    bool x88; char unknown_0x89[7];
    G_0050AC00* x90; int x94, x98;
    char x9c[0xc];
    Q_0050AC00* xa8;
    Item_0050AC00** xac; Item_0050AC00** xb0; char unknown_0xb4[4];
    T3* xb8; T3* xbc;
    char unknown_0xc0[0x54];
    char x114[0xc];
    int x120;
    char unknown_0x124[0x5c];
    Node_0050AC00* x180;
    char unknown_0x184[0x14];
    int x198, x19c, x1a0, x1a4, x1a8, x1ac, x1b0, x1b4; char unknown_0x1b8[4];
    int x1bc;
    char FUN_005e8cd0_0050AC00(S*);
    char Write(S*);
};
void FUN_005da580_0050AC00(S*, void*);
char FUN_005d99a0_0050AC00(S*, void*);
void FUN_005da0a0_0050AC00(S*, void*);
char Auto_0050AC00::Write(S* s)
{
    s->s7(8);
    char r = FUN_005e8cd0_0050AC00(s);
    if (r) {
        FUN_005da580_0050AC00(s, x38);
        FUN_005da580_0050AC00(s, x44);
        FUN_005da580_0050AC00(s, x50);
        s->s12(x74);
        s->s12(x78);
        s->s9(x7c);
        s->s9(x80);
        G_0050AC00 *g = x90;
        if (g && !g->s12(8))
            FUN_005d99a0_0050AC00(s, x90);
        else
            FUN_005d99a0_0050AC00(s, 0);
        s->s12(x94);
        s->s12(x98);
        FUN_005da580_0050AC00(s, x9c);
        FUN_005d99a0_0050AC00(s, xa8);
        s->s9(xb0 - xac);
        Item_0050AC00** ip = xac;
        if (ip != xb0) {
            do {
                Item_0050AC00* i = *ip;
                s->s9(i->x4);
                i->s1(s);
                ip++;
            } while (ip != xb0);
        }
        s->s9(xbc - xb8);
        T3* t = xb8;
        if (t != xbc) {
            do {
                T3 c;
                c.a = t->a;
                c.b = t->b;
                c.c = t->c;
                FUN_005da0a0_0050AC00(s, &c);
                t++;
            } while (t != xbc);
        }
        FUN_005da0a0_0050AC00(s, x114);
        s->s9(x120);
        Q_0050AC00* q = 0;
        int count = 0;
        Node_0050AC00* n = x180->next;
        if (n != x180) {
            do {
                Obj_0050AC00* o = n->val;
                if (o) o->AddRef();
                if (o->QI(0xe4fda3d4, &q)) {
                    count++;
                    q->Release();
                }
                o->Release();
                n = n->next;
            } while (n != x180);
        }
        s->s9(count);
        n = x180->next;
        if (n != x180) {
            do {
                Obj_0050AC00* o = n->val;
                if (o) o->AddRef();
                if (o->QI(0xe4fda3d4, &q)) {
                    FUN_005d99a0_0050AC00(s, q);
                    q->Release();
                }
                o->Release();
                n = n->next;
            } while (n != x180);
        }
        s->s12(x198);
        s->s12(x19c);
        s->s12(x1a0);
        s->s12(x1a4);
        s->s12(x1a8);
        s->s12(x1ac);
        s->s12(x1b0);
        s->s12(x1b4);
        s->s5(x88);
        s->s9(x1bc);
    }
    return r;
}
