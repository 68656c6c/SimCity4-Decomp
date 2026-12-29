//@@block 0069FD70
template <class T> struct W_prmw_0069FD70 { T v; W_prmw_0069FD70() {} W_prmw_0069FD70(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_0069FD70 &operator=(T x) { v = x; return *this; } };
struct G991_VB8_0069FD70 { unsigned char* b; unsigned char* e; unsigned char* c; };
struct G991_VV_0069FD70 { G991_VB8_0069FD70* b; G991_VB8_0069FD70* e; G991_VB8_0069FD70* c; };
struct G991_Grid_0069FD70 {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual int CellSize(); virtual void vfn_0x2c(); virtual int SizeX(); virtual int SizeZ();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual G991_VV_0069FD70* Data();
};
struct G991_Occ_0069FD70 {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int Test(int, int);
};
extern G991_Occ_0069FD70* g991_occ_0069FD70;
struct G991_Crime_0069FD70 { char pad_0xad[0x5c]; G991_Grid_0069FD70* grid; char pad_0xad60[0xc]; W_prmw_0069FD70<float> avg; void ComputeAverageCrime(); };
#pragma code_seg(".text$0069FD70")
void G991_Crime_0069FD70::ComputeAverageCrime()
{
    G991_Occ_0069FD70* occ = g991_occ_0069FD70;
    G991_VV_0069FD70* data = grid->Data();
    int nx = grid->SizeX();
    int nz = grid->SizeZ();
    int cell = grid->CellSize();
    __int64 sum = 0;
    __int64 cnt = 0;
    {
        int x = 0;
        for (int i = 0; i < nx; i++)
        {
            G991_VB8_0069FD70* row = data->b + i;
            int z = 0;
            for (int j = 0; j < nz; j++)
            {
                if (occ->Test(x, z))
                {
                    sum += row->b[j];
                    cnt++;
                }
                z += cell;
            }
            x += cell;
        }
        avg = (float)sum / (float)cnt;
    }
}
#pragma code_seg()






