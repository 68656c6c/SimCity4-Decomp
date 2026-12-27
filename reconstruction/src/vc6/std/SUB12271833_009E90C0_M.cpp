// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
// Origin: STLport 4.5.3/4.6.x, src/fstream.cpp (the file-size helper of _Filebuf_base, Win32 branch).
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(void*, unsigned long*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
union LARGE_INTEGER { struct { unsigned long LowPart; long HighPart; }; __int64 QuadPart; };
struct FileHandle {
    void* file;
    unsigned long Size() const;
};
#pragma code_seg(".text$009E90C0")
unsigned long FileHandle::Size() const
{
    LARGE_INTEGER size;
    size.LowPart = GetFileSize(file, (unsigned long*)&size.HighPart);
    if (size.LowPart == 0xffffffff && GetLastError())
        return 0;
    return size.LowPart;
}
