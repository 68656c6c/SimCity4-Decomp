// flags: vc6pp

extern "C" void __cdecl Cleanup_86EAC0_0086A930(void);
extern "C" int __cdecl atexit_9EF059_0086A930(void (__cdecl *)(void));
int __cdecl Start_86A260_0086A930(void);
void __cdecl Go_869B10_0086A930(void);
extern char g_inited_B508E6_0086A930;



#pragma code_seg(".text$0086A930")
int __cdecl Init_0086A930_0086A930(void)
{
    if (!g_inited_B508E6_0086A930) {
        atexit_9EF059_0086A930(Cleanup_86EAC0_0086A930);
        g_inited_B508E6_0086A930 = 1;
    }
    int r = Start_86A260_0086A930();
    if (r >= 0)
        Go_869B10_0086A930();
    return r;
}
#pragma code_seg()
