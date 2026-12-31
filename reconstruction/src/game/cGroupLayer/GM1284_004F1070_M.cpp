#include <vector>
#include <list>
struct gm1284_X4F1 {
    int a;
    std::vector<int> v;
    void Cleanup();
    ~gm1284_X4F1() { Cleanup(); }
};
struct gm1284_RC4F1 {
    virtual void v0();
    int cnt;
    gm1284_X4F1 x;
    int f18;
    std::list<long> l;
    ~gm1284_RC4F1() {}
    int Release();
};
#pragma code_seg(".text$004F1070")
int gm1284_RC4F1::Release()
{
    if (cnt > 1) return --cnt;
    this->gm1284_RC4F1::~gm1284_RC4F1();
    operator delete(this);
    return 0;
}
#pragma code_seg()




