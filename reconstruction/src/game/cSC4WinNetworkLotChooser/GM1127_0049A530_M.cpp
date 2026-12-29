//@@block 0049A530
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern char DAT_00a80810[];
void* FUN_0090cf54(unsigned);
void FUN_0090cf63(void*);
struct Str {
    void* vp; char* b; char* e; char* c; int rc;
    char* FUN_009d7e63();
    __forceinline void init() {
        b = 0; e = 0; c = 0;
        b = (char*)FUN_0090cf54(8);
        e = b;
        c = b + 8;
        *b = 0;
        vp = DAT_00a80810;
        rc = 0;
    }
    __forceinline void done() {
        vp = DAT_00a80810;
        if (b) FUN_0090cf63(b);
    }
};
void FUN_0090f574(Str*, const char*, ...);
struct Conf {
    V1 V1 virtual void Release();
    V1 virtual unsigned GetId();
    virtual void GetName(Str*);
    virtual unsigned GetType();
};
struct Node { char color; Node* parent; Node* left; Node* right; Conf* val; };
struct Set {
    Node* head; unsigned size; char cmp;
    void FUN_00499f50(Node*);
};
struct Prov { V4 V1 V1 virtual void GetAll(Set*); };
struct ListCtl {
    V64 V16 V16 V1 V1 virtual void Clear();
    V4 V4 V1 V1 V1 V1 V1 virtual void SetText(int, int, char*, int, int, int);
    V16 V1 V1 virtual void Sort(int, int, int, int);
};
struct Chooser {
    char pad_0xad[0x128];
    Prov* prov;
    ListCtl* list;
    char pad_0xad130[0x10];
    int a140; int a144;
    void SetupLotConfigurationList();
};
__forceinline Node* NextNode(Node* p)
{
    if (p->right != 0) {
        p = p->right;
        while (p->left != 0) p = p->left;
    } else {
        Node* q = p->parent;
        while (p == q->right) { p = q; q = q->parent; }
        if (p->right != q) p = q;
    }
    return p;
}
#pragma code_seg(".text$0049A530")
void Chooser::SetupLotConfigurationList()
{
    Chooser* self = this;
    list->Clear();
    if (prov == 0)
    {
        return;
    }
    Set s;
    s.head = 0;
    s.head = (Node*)FUN_0090cf54(0x14);
    s.size = 0;
    s.head->color = 0;
    s.head->parent = 0;
    s.head->left = s.head;
    s.head->right = s.head;
    prov->GetAll(&s);
    if (s.size != 0)
    {
        long row = 0;
        Node* end = s.head;
        Node* it = end->left;
        Node* c_193 = end;
        while (it != c_193)
        {
            Conf* c = it->val;
            Str s3;
            Str s1;
            Str s2;
            s1.init();
            s2.init();
            s3.init();
            FUN_0090f574(&s1, "0x%08x", c->GetId());
            int t = c->GetType();
            c->GetName(&s2);
            FUN_0090f574(&s3, "0x%08x - %s", t, s2.FUN_009d7e63());
            self->list->SetText(0, row, s1.b, s1.e - s1.b, 1, 0);
            int a_86 = s3.e - s3.b;
            self->list->SetText(1, row, s3.b, a_86, 1, 0);
            ++row;
            c->Release();
            s3.done();
            s2.done();
            s1.done();
            Node* c_114 = *(Node* volatile*)&it;
            it = NextNode(c_114);
        }
        ListCtl* c_136 = self->list;
        if (c_136)
        {
            c_136->Sort(self->a140, self->a144, 1, 0);
        }
    }
    if (s.size != 0)
    {
        Node* a_144 = s.head->parent;
        s.FUN_00499f50(a_144);
        s.head->left = s.head;
        s.head->parent = 0;
        s.head->right = s.head;
        s.size = 0;
    }
    if (s.head)
    {
        FUN_0090cf63(s.head);
    }
}
#pragma code_seg()




