// d26 draft batch: rb-tree helpers 0x40ADD0-0x40DE40

struct d26Node_0040D540 {
    char color;
    d26Node_0040D540 *parent, *left, *right;
};

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg(".text$0040D540")
void d26RotateLeft_40D540(d26Node_0040D540 *x, d26Node_0040D540 **root)
{
    d26Node_0040D540 *y = x->right;
    x->right = y->left;
    if (y->left != 0)
        y->left->parent = x;
    y->parent = x->parent;
    if (x == *root) {
        *root = y;
        y->left = x;
        x->parent = y;
        return;
    }
    d26Node_0040D540 *p = x->parent;
    if (x == p->left) {
        p->left = y;
        y->left = x;
        x->parent = y;
        return;
    }
    p->right = y;
    y->left = x;
    x->parent = y;
}
#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()
