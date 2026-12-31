#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Occ12 { V16 V16 V16 V1 virtual int s49(); };
struct Net12 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual int* s15(Occ12*, unsigned char, int, int);
    char p[0x38]; bool b3c;
    void Edge(Occ12*, int, char*, char*, unsigned char);
    void Props(Occ12*, char*, int);
    void F(Occ12* occ, char* data, int unused);
};
#pragma code_seg(".text$004AFC20")
void Net12::F(Occ12* occ, char* data, int)
{
    int nb[4];
    nb[0] = 0;
    nb[1] = 0;
    nb[2] = 0;
    nb[3] = 0;
    char* in = data + 8;
    if (occ->s49())
    {
        in[0x50] = 0;
        in[0x64] = 1;
        unsigned char i = 0;
        int* p = nb;
        data = (char*)(in);
        while (i < 4)
        {
            *p = 0;
            int* r = s15(occ, i, 0, 0);
            if (r != 0)
            {
                *p = *r;
            }
            Edge(occ, *p, in, data, i);
            ++i;
            data += 0x14;
            p++;
        }
        Props(occ, in, 1);
        b3c = 1;
    }
}
#pragma code_seg()
