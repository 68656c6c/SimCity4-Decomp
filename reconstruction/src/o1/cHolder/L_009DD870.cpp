// flags: o1
#include "gzcom.h"

struct cHolder
{
    cIGZUnknown *obj;   // +0x00
    void Forward();
};

#pragma code_seg(".text$009DD870")
void cHolder::Forward()
{
    obj->Release();
}
#pragma code_seg()
