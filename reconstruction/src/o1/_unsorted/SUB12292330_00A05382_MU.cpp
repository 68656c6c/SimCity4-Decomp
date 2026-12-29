// flags: o1
// Import stubs of DSOUND and VERSION: the original links the import libraries' thunks
extern "C" __declspec(dllimport) long __stdcall DirectSoundCreate(const void *device, void **sound, void *outer);
extern "C" __declspec(dllimport) long __stdcall DirectSoundEnumerateA(void *callback, void *context);
extern "C" __declspec(dllimport) int __stdcall VerQueryValueA(const void *block, const char *subBlock, void **buffer, unsigned int *length);
extern "C" __declspec(dllimport) int __stdcall GetFileVersionInfoA(const char *fileName, unsigned long handle, unsigned long length, void *data);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileVersionInfoSizeA(const char *fileName, unsigned long *handle);
#pragma code_seg(".text$00A05382")
long __stdcall DirectSoundCreate_00A05382(const void *device, void **sound, void *outer)
{
    return DirectSoundCreate(device, sound, outer);
}
#pragma code_seg(".text$00A05388")
long __stdcall DirectSoundEnumerateA_00A05388(void *callback, void *context)
{
    return DirectSoundEnumerateA(callback, context);
}
#pragma code_seg(".text$00A0538E")
int __stdcall VerQueryValueA_00A0538E(const void *block, const char *subBlock, void **buffer, unsigned int *length)
{
    return VerQueryValueA(block, subBlock, buffer, length);
}
#pragma code_seg(".text$00A05394")
int __stdcall GetFileVersionInfoA_00A05394(const char *fileName, unsigned long handle, unsigned long length, void *data)
{
    return GetFileVersionInfoA(fileName, handle, length, data);
}
#pragma code_seg(".text$00A0539A")
unsigned long __stdcall GetFileVersionInfoSizeA_00A0539A(const char *fileName, unsigned long *handle)
{
    return GetFileVersionInfoSizeA(fileName, handle);
}
#pragma code_seg()
