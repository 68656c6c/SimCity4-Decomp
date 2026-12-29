//@@block 008005F0
struct C805 { virtual void a0(); virtual void AddRef(); int sub; bool M(unsigned id, void **out); };
#pragma code_seg(".text$008005F0")
bool C805::M(unsigned id, void **out)
{
    *out = 0;
    switch (id)
    {
        case 0x1ab50c3f:
        *out = this;
        break;
        case 0x456b8f1d:
        *out = this ? (void*)&sub : 0;
        break;
        default:
        *out = 0;
        return false;
    }
    if (!(*out))
    {
        return false;
    }
    else
    {
        AddRef();
        return true;
    }
}

#pragma code_seg()




