#include "cS3DVector3.h"
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
extern const float g_eps_4E5D50_004E5D50;
__forceinline bool Near_4E5D50_004E5D50(const cS3DVector3& a, const cS3DVector3& b) { return (float)fabs(a.x - b.x) < 0.0001f && (float)fabs(a.y - b.y) < 0.0001f && (float)fabs(a.z - b.z) < 0.0001f; }
struct Msg_4E5D50_004E5D50 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
template <class T> struct ARef_4E5D50_004E5D50 {
    ARef_4E5D50_004E5D50() : p(0) {}
    ARef_4E5D50_004E5D50(T* q) : p(q) { if (p) p->AddRef(); }
    ~ARef_4E5D50_004E5D50() { if (p) p->Release(); }
    void** AsPPVoid() { if (p) { T* old = p; p = 0; old->Release(); } return (void**)&p; }
    operator T*() const { return p; }
    T* p;
};
struct Bus_4E5D50_004E5D50 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void Post(Msg_4E5D50_004E5D50*);
  virtual void Make(unsigned, unsigned, void**, int, int, int, int);
};
extern Bus_4E5D50_004E5D50* g_bus_4E5D50_004E5D50;
struct Loop_4E5D50_004E5D50 { Loop_4E5D50_004E5D50* next; Loop_4E5D50_004E5D50* prev; int name; int id; cS3DVector3 pos; int vol; };
struct Snd_4E5D50_004E5D50 {
  void SetPosition(cS3DVector3*, bool);
  void SetVolume(int, bool);
  void Update(cS3DVector3*);
  int GetVolume();
  void Tick(float);
};
int SoundReady_4E5D50_004E5D50();
int NewSoundId_4E5D50_004E5D50();
struct Layer_004E5D50 {
  char unknown_0x00[0xc8]; cS3DVector3 pos; char pad_0xd4[0xe4 - 0xd4]; int vol; Snd_4E5D50_004E5D50 snd; char pad_0xe9[0x184 - 0xe9]; Loop_4E5D50_004E5D50* head;
  void Prepare_004E5D50();
  void _UpdateAmbienceLoops(unsigned dt);
};
#pragma code_seg(".text$004E5D50")
void Layer_004E5D50::_UpdateAmbienceLoops(unsigned dt)
{
    Prepare_004E5D50();
    Loop_4E5D50_004E5D50* h = head;
    for (Loop_4E5D50_004E5D50* e = h->next; e != h; e = e->next) {
        ARef_4E5D50_004E5D50<Msg_4E5D50_004E5D50> msg;
        if (vol != 0 && e->id == 0) {
            snd.SetPosition(&pos, true);
            snd.SetVolume(vol, true);
            e->vol = 0;
            e->pos.x = 0;
            e->pos.y = 0;
            e->pos.z = 0;
            (void)(SoundReady_4E5D50_004E5D50() || ARef_4E5D50_004E5D50<Msg_4E5D50_004E5D50>());
            e->id = NewSoundId_4E5D50_004E5D50();
            Bus_4E5D50_004E5D50* b = g_bus_4E5D50_004E5D50;
            b->Make(0xea451903, 0x5b523ba4, msg.AsPPVoid(), e->name, e->id, 1, vol);
            g_bus_4E5D50_004E5D50->Post(msg);
        }
        if (vol == 0 && e->id != 0) {
            Bus_4E5D50_004E5D50* b = g_bus_4E5D50_004E5D50;
            b->Make(0x6a451908, 0x5b523ba4, msg.AsPPVoid(), e->id, 0, 0, 0);
            g_bus_4E5D50_004E5D50->Post(msg);
            e->id = 0;
        }
        snd.SetPosition(&pos, false);
        snd.Update(&pos);
        snd.SetVolume(vol, false);
        vol = snd.GetVolume();
        if (e->vol != vol) {
            e->vol = vol;
            if (e->id != 0) {
                Bus_4E5D50_004E5D50* b = g_bus_4E5D50_004E5D50;
                b->Make(0x4a451915, 0x5b523ba4, msg.AsPPVoid(), e->id, e->vol, 0, 0);
                g_bus_4E5D50_004E5D50->Post(msg);
            }
        }
        if (!Near_4E5D50_004E5D50(e->pos, pos)) {
            if (e->id != 0) {
                Bus_4E5D50_004E5D50* b = g_bus_4E5D50_004E5D50;
                b->Make(0xca45190f, 0x5b523ba4, msg.AsPPVoid(), e->id, (int)pos.x, (int)pos.y, (int)pos.z);
                g_bus_4E5D50_004E5D50->Post(msg);
                e->pos = pos;
            }
        }
    }
    snd.Tick((float)dt);
}
