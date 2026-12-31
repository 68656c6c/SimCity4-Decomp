#include <vector>
#include <string>
#include <algorithm>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
int __cdecl SpecAtoi_0068A640(const char*);
__int64 __cdecl RZStringToInt64_0068A640(const char*);
double __cdecl RZStringToDouble_0068A640(const char*);
struct __declspec(novtable) IStr_68A640_0068A640 { virtual bool QueryInterface(unsigned, void**); virtual unsigned AddRef(); virtual unsigned Release(); };
class RStr_68A640_0068A640 : public IStr_68A640_0068A640, public std::string {
public:
    RStr_68A640_0068A640() : refCount(0) {}
    virtual ~RStr_68A640_0068A640() {}
    unsigned refCount;
};
struct Obj_0068A640 { V1 V1 virtual void Release(); V64 V16 V16 V4 V4 V4 virtual void Cell(int, int, RStr_68A640_0068A640*); };
struct View2_0068A640 {
    V1 V1 V1 virtual int Kind(); virtual unsigned Size();
    V64 V16 V4 V4 V1 V1 virtual char* d17c(); V1 virtual char* d184(); V1 virtual short* d18c(); V1 virtual short* d194(); V1 virtual int* d19c(); V1 virtual int* d1a4();
    V4 V1 virtual float* d1bc();
};
struct Base2_0068A640 { V16 V16 V4 virtual void Find(unsigned, unsigned, Obj_0068A640**); };
struct Sink_0068A640 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Set(View2_0068A640*); };
struct GridView_0068A640 { void GetValue(Sink_0068A640*); };
#pragma code_seg(".text$0068A640")
void GridView_0068A640::GetValue(Sink_0068A640* out)
{
    View2_0068A640* v = (View2_0068A640*)((char*)this + 4);
    int rows = v->Size() >> 4;
    int row;
    Obj_0068A640* obj = 0;
    ((Base2_0068A640*)((char*)this - 0xd8))->Find(0xaa09aaf3, 0xdaa6b9be, &obj);
    switch (v->Kind()) {
    case 0x8002: case 0x8004: case 0x8006: {
        std::vector<unsigned long> vec(rows << 4);
        for (row = 0; row < rows; row++) {
            for (int col = 0; col < 16; col++) {
                RStr_68A640_0068A640 s;
                obj->Cell(col, row, &s);
                vec[row * 16 + col] = SpecAtoi_0068A640(s.c_str());
            }
        }
        switch (v->Kind()) {
        case 0x8006: std::copy(vec.begin(), vec.end(), v->d19c()); break;
        case 0x8004: std::copy(vec.begin(), vec.end(), v->d18c()); break;
        case 0x8002: std::copy(vec.begin(), vec.end(), v->d17c()); break;
        }
        break;
    }
    case 0x8003: case 0x8005: case 0x8007: {
        std::vector<unsigned long> vec(rows << 4);
        for (row = 0; row < rows; row++) {
            for (int col = 0; col < 16; col++) {
                RStr_68A640_0068A640 s;
                obj->Cell(col, row, &s);
                vec[row * 16 + col] = (unsigned long)RZStringToInt64_0068A640(s.c_str());
            }
        }
        switch (v->Kind()) {
        case 0x8007: std::copy(vec.begin(), vec.end(), v->d1a4()); break;
        case 0x8005: std::copy(vec.begin(), vec.end(), v->d194()); break;
        case 0x8003: std::copy(vec.begin(), vec.end(), v->d184()); break;
        }
        break;
    }
    case 0x8008: case 0x8009: break;
    case 0x800a: {
        float* d = v->d1bc();
        for (row = 0; row < rows; row++) {
            for (int col = 0; col < 16; col++) {
                RStr_68A640_0068A640 s;
                obj->Cell(col, row, &s);
                d[row * 16 + col] = (float)RZStringToDouble_0068A640(s.c_str());
            }
        }
        break;
    }
    }
    out->Set(v);
    if (obj) obj->Release();
}
#pragma code_seg()
