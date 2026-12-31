#include <list>
#include <vector>
struct IAlarmOcc_004EA690 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c();
    virtual bool HasFlag(int f); };
struct IAudioClock_004EA690 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual unsigned f28();
    virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual unsigned f34(); };
extern IAudioClock_004EA690 *g_clock_b43dbc_004EA690;
struct sAlarmInfo_004EA690 {
    IAlarmOcc_004EA690 *occ; unsigned id; float time; unsigned count; std::vector<float> vals; bool b0_004EA690; bool b1;
    sAlarmInfo_004EA690() : time(0.0f), count(0), b0_004EA690(false), b1(false) {}
};
struct cSC4AudioAmbienceManager_004EA690 {
    char unknown_0x00[0x4c]; std::list<sAlarmInfo_004EA690> alarms;
    bool AddAlarmOccupant(IAlarmOcc_004EA690 *occ, unsigned id, const std::vector<float> &vals, bool flag);
};
#pragma code_seg(".text$004EA690")
bool cSC4AudioAmbienceManager_004EA690::AddAlarmOccupant(IAlarmOcc_004EA690 *occ, unsigned id, const std::vector<float> &vals, bool flag)
{
    if (!occ) return false;
    if (!occ->HasFlag(5)) return false;
    if (occ->HasFlag(0x10)) return false;
    occ->AddRef();
    IAudioClock_004EA690 *clk = g_clock_b43dbc_004EA690;
    if (clk) clk->AddRef();
    unsigned a = clk->f28();
    unsigned b = clk->f34();
    {
        sAlarmInfo_004EA690 info;
        info.occ = occ;
        info.id = id;
        info.vals = vals;
        info.count = vals.size();
        info.time = (float)(b / 60) + (float)a;
        info.b1 = flag;
        alarms.push_back(info);
    }
    clk->Release();
    return true;
}
#pragma code_seg()
// @place 004EA100 ?_M_create_node@?$list@UsAlarmInfo_004EA690@@V?$allocator@UsAlarmInfo_004EA690@@@_STL@@@_STL@@IAEPAU?$_List_node@UsAlarmInfo_004EA690@@@2@ABUsAlarmInfo_004EA690@@@Z
