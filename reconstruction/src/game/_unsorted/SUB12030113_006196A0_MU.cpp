// NM 006196A0: 235 B vs 233(orig 237?); 4 lines: mid loop copies p into ecx before inc (c_656 temp); was 5 but draft read uninitialised j
struct G178_C_006196A0_006196A0 {
	virtual void v0_006196A0();
	virtual void v1_006196A0();
	virtual void v2_006196A0();
	virtual void v3();
	virtual void v4();
	virtual void v5_006196A0();
	virtual void v6_006196A0();
	virtual void v7_006196A0();
	virtual void v8_006196A0();
	virtual void v9_006196A0();
	virtual void v10_006196A0();
	virtual void v11_006196A0();
	virtual unsigned M30_006196A0();
	virtual void v13_006196A0();
	virtual void v14_006196A0();
	virtual void v15_006196A0();
	virtual void v16_006196A0();
	virtual void v17_006196A0();
	virtual void v18_006196A0();
	virtual void v19_006196A0();
	virtual void v20_006196A0();
	virtual void v21_006196A0();
	virtual void v22_006196A0();
	virtual void v23_006196A0();
	virtual void v24_006196A0();
	virtual void v25_006196A0();
	virtual void v26_006196A0();
	virtual void v27_006196A0();
	virtual void v28_006196A0();
	virtual void v29_006196A0();
	virtual void v30_006196A0();
	virtual void v31_006196A0();
	virtual void v32_006196A0();
	virtual void v33_006196A0();
	virtual void v34_006196A0();
	virtual void v35_006196A0();
	virtual void v36_006196A0();
	virtual void v37_006196A0();
	virtual void v38_006196A0();
	virtual void v39_006196A0();
	virtual void v40_006196A0();
	virtual void v41_006196A0();
	virtual void v42_006196A0();
	virtual void v43_006196A0();
	virtual void v44_006196A0();
	virtual void v45_006196A0();
	virtual void v46_006196A0();
	virtual void v47_006196A0();
	virtual void v48_006196A0();
	virtual void MC4_006196A0();
	char pad_0x4[0x144 - 4];
	unsigned char grid[1][4];
	char Exists(int idx, unsigned char a, unsigned char b);
};
#pragma code_seg(".text$006196A0")
char G178_C_006196A0_006196A0::Exists(int idx, unsigned char a, unsigned char b)
{
    char r = 0;
    if (!(M30_006196A0() & 0x2000))
        MC4_006196A0();
    if (a == 0xff)
    {
        if (b == 0xff)
        {
            for (unsigned char i = 0; i < 4; i++)
                for (unsigned char j = 0; j < 4; j++)
                    r += (grid[idx][i] & (1 << j)) != 0;
            return r;
        }
        for (unsigned char i = 0; i < 4; i++)
            r += (grid[idx][i] & (1 << b)) != 0;
        return r;
    }
    if (b == 0xff)
    {
        for (unsigned char j = 0; j < 4; j++)
            r += (grid[idx][a] & (1 << j)) != 0;
        return r;
    }
    return (grid[idx][a] & (1 << b)) != 0;
}
#pragma code_seg()
// submitted: wave12-b; model claude-opus-5-5
