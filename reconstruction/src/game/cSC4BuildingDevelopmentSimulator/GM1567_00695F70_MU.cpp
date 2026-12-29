//@@block 00695F70

struct K695_00695F70 { int a; int b; };
struct N695_00695F70 { N695_00695F70 *p0; N695_00695F70 *parent; N695_00695F70 *left; N695_00695F70 *right; K695_00695F70 key; };
inline bool Less695_00695F70(const K695_00695F70 &x, const K695_00695F70 &y) { return x.a < y.a || (!(y.a < x.a) && x.b < y.b); }
struct T695_00695F70 { N695_00695F70 *header; N695_00695F70 *find(const K695_00695F70 *k); };
#pragma code_seg(".text$00695F70")
N695_00695F70 *T695_00695F70::find(const K695_00695F70 *k)
{
    N695_00695F70 *y = header;
    N695_00695F70 *x = header->parent;
    while (x != 0)
    {
        if (!Less695_00695F70(x->key, *k))
        {
            y = x;
            x = x->left;
        }
        else
        {
            x = x->right;
        }
    }
    if (y == header || Less695_00695F70(*k, y->key))
    {
        y = header;
    }
    return y;
}
#pragma code_seg()


