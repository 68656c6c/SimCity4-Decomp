#include <string>
struct gm1270_Cam7CC
{
    virtual ~gm1270_Cam7CC() {}
    char unknown_0x04[0x148];
    std::string s;
    gm1270_Cam7CC *del(unsigned char fl);
};
#pragma code_seg(".text$007CCC20")
gm1270_Cam7CC *gm1270_Cam7CC::del(unsigned char fl)
{
    this->gm1270_Cam7CC::~gm1270_Cam7CC();
    if (fl & 1)
        operator delete(this);
    return this;
}
#pragma code_seg()






