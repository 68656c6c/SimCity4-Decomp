// d26 draft batch: ref-keyed map (0x40E000-0x40F080)
typedef unsigned int uint32_t;

struct d26Key { virtual void f0(); virtual void AddRef(); virtual void Release(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual int Id(); };
struct d26KNode {
    char color;
    d26KNode *parent, *left, *right;
    d26Key *key;
    int val;
};
struct d26KHdr { d26KNode *head; int count; };

struct d26KMap {
    d26KHdr *h;
    int count;
    d26KNode *Lower_40E000(d26Key **k);
    void Insert_40E090(d26KNode **out, int x, d26KNode *y, d26Key **v, int dummy);
    void Dtor_40E960();
    void Dtor_40ECE0();
    d26KMap *Find_40F080(d26KMap *res, int *k);
};

#pragma code_seg(".text$0040E000")
d26KNode *d26KMap::Lower_40E000(d26Key **k)
{
    d26KNode *r = (d26KNode *)h;
    d26KNode *n = ((d26KNode *)h)->parent;
    while (n != 0)
    {
        int a = n->key->Id();
        int b = (*k)->Id();
        bool less;
        if (a != b)
        {
            less = a < b;
        }
        else
        {
            less = (uint32_t)n->key < (uint32_t)*k;
        }
        if (!less)
        {
            r = n;
            n = n->left;
        }
        else
        {
            n = n->right;
        }
    }
    return r;
}
#pragma code_seg()
