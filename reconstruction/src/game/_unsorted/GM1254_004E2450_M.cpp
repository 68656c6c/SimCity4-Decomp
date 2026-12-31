#include <vector>
struct gm1254_RC4E2 {
    virtual void v0();
    int cnt;
    std::vector<int> v8;
    ~gm1254_RC4E2() {}
    int Release();
};
#pragma code_seg(".text$004E2450")
int gm1254_RC4E2::Release()
{
    if (cnt > 1) return --cnt;
    this->gm1254_RC4E2::~gm1254_RC4E2();
    operator delete(this);
    return 0;
}
#pragma code_seg()
