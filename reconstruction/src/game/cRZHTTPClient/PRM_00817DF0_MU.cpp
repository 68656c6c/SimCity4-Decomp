extern "C" int __cdecl _stricmp(const char *, const char *);
extern char DAT_00abf810_00817DF0[];
extern char DAT_00abf858[][4];
struct G168_00817DF0_00817DF0 {
    static long F(const char *s, bool full);
};
#pragma code_seg(".text$00817DF0")
long G168_00817DF0_00817DF0::F(const char *s, bool full)
{
    if (full != 0)
    {
        unsigned i = 0;
        if (i < 7)
        {
            do
            {
                const char * c_26;
                {
                    c_26 = s;
                }
                {
                    if (_stricmp(c_26, DAT_00abf810_00817DF0 + i * 10) == 0)
                    {
                        return i + 1;
                    }
                }
                i++;
            }
            while (i < 7);
        }
    }
    else
    {
        {
            unsigned i = 0;
            if (i < 7)
            {
                do
                {
                    {
                        {
                            if (0 == _stricmp(s, DAT_00abf858[i]))
                            {
                                return i + 1;
                            }
                        }
                    }
                    i++;
                }
                while (i < 7);
            }
        }
    }
    return 0;
}
#pragma code_seg()
