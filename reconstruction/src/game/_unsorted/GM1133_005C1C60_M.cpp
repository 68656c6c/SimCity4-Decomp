extern "C" __declspec(dllimport) void *__stdcall HttpOpenRequestA(void *, const char *, const char *, const char *, const char *, const char **, unsigned long, unsigned long);
extern "C" __declspec(dllimport) int __stdcall HttpSendRequestA(void *, const char *, unsigned long, void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall InternetQueryDataAvailable(void *, unsigned long *, unsigned long, unsigned long);
extern "C" __declspec(dllimport) int __stdcall InternetReadFile(void *, void *, unsigned long, unsigned long *);
extern "C" __declspec(dllimport) int __stdcall InternetCloseHandle(void *);
struct Str5C {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual const char *ToChar(); };
struct Sink5C {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void Write(void *, unsigned long); };
struct Http5C { int p0; void *conn; int p8; char secure; char FUN_005c1c60(Str5C *path, Sink5C *sink); };
extern char DAT_00a80bf0[];
#pragma code_seg(".text$005C1C60")
char Http5C::FUN_005c1c60(Str5C *path, Sink5C *sink)
{
    char ok = 0;
    if (conn) {
        void *h;
        if (secure)
            h = HttpOpenRequestA(conn, "GET", path->ToChar(), "HTTP/1.0", DAT_00a80bf0, 0, 0x4800000, 0);
        else
            h = HttpOpenRequestA(conn, "GET", path->ToChar(), "HTTP/1.0", DAT_00a80bf0, 0, 0x4000000, 0);
        if (h) {
            if (HttpSendRequestA(h, 0, 0, 0, 0)) {
                unsigned long avail = 0;
                unsigned long got = 0;
                char *buf = 0;
                do {
                    if (InternetQueryDataAvailable(h, &avail, 0, 0)) {
                        if (avail <= 0) break;
                        if (buf) delete[] buf;
                        buf = new char[avail];
                        if (InternetReadFile(h, buf, avail, &got)) sink->Write(buf, got);
                    }
                } while (avail > 0);
                if (buf) delete[] buf;
                ok = 1;
            }
            InternetCloseHandle(h);
        }
    }
    return ok;
}
#pragma code_seg()









