//@@block 004EAF20
struct Msg879 {
    virtual bool QI(unsigned, void**);
    virtual unsigned AddRef();
    virtual unsigned Release();
    virtual void vfn_0xc();
    virtual unsigned GetType();
};
struct Mgr879 {
    bool Init();
    void Automaton(Msg879*);
    bool Shutdown();
    void UpdateRect();
    bool Automaton2(Msg879*);
    void Railway(Msg879*);
    void ReadTuning();
    void Occupant(Msg879*);
};
struct AMI879 {
    __forceinline Mgr879* o() { return (Mgr879*)((char*)this - 4); }
    bool DoMessage(Msg879* msg);
};
#pragma code_seg(".text$004EAF20")
bool AMI879::DoMessage(Msg879* in)
{
    if (in == 0) return false;
    Msg879* msg = 0;
    in->QI(0x65297976, (void**)&msg);
    if (msg == 0) return false;
    switch (msg->GetType()) {
    case 0x26d31ec1: {
        bool r = o()->Init();
        if (msg) msg->Release();
        return r;
    }
    case 0x09d92fc3:
        o()->Automaton(msg);
        break;
    case 0x26d31ec2: {
        bool r = o()->Shutdown();
        if (msg) msg->Release();
        return r;
    }
    case 0x8a4a69c7:
        o()->UpdateRect();
        break;
    case 0x4348b111: {
        bool r = o()->Automaton2(msg);
        if (msg) msg->Release();
        return r;
    }
    case 0x8a878385:
        o()->Railway(msg);
        break;
    case 0xc53d10aa:
        o()->ReadTuning();
        break;
    case 0x99ef1142:
    case 0x99ef1143:
    case 0x99ef1146:
    case 0xe8bda2e7:
    case 0xe99b3d4d:
        o()->Occupant(msg);
        break;
    }
    if (msg) msg->Release();
    return true;
}
#pragma code_seg()








