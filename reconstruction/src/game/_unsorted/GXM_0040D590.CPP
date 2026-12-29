// d26 draft batch: rb-tree helpers 0x40ADD0-0x40DE40

struct d26Node_0040D590 {
    char color;
    d26Node_0040D590 *parent, *left, *right;
};

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg(".text$0040D590")
void d26RotateRight_40D590(d26Node_0040D590 *x, d26Node_0040D590 **root)
{
    d26Node_0040D590 *y = x->left;
    x->left = y->right;
    if (y->right != 0)
        y->right->parent = x;
    y->parent = x->parent;
    if (x == *root) {
        *root = y;
        y->right = x;
        x->parent = y;
        return;
    }
    d26Node_0040D590 *p = x->parent;
    if (x == p->right) {
        p->right = y;
        y->right = x;
        x->parent = y;
        return;
    }
    p->left = y;
    y->right = x;
    x->parent = y;
}
#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()
