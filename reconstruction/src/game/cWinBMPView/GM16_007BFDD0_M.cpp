struct G16Bmp { void FreeMemory(void *p); };
#pragma code_seg(".text$007BFDD0")
void G16Bmp::FreeMemory(void *p)
{
    operator delete(p);
}
#pragma code_seg()
