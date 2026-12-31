typedef unsigned char byte;
extern "C" __declspec(dllimport) int __stdcall InternetCloseHandle(void *);
struct gm1250_J_C
{
    void *h;
    virtual ~gm1250_J_C()
    {
        if (h) {
            InternetCloseHandle(h);
            h = 0;
        }
    }
    gm1250_J_C *DelDtor(byte flags);
};
#pragma code_seg(".text$005C1EE0")
gm1250_J_C *gm1250_J_C::DelDtor(byte flags)
{
  this->gm1250_J_C::~gm1250_J_C();
  if ((flags & 1) != 0) {
    operator delete(this);
  }
  return this;
}
#pragma code_seg()



