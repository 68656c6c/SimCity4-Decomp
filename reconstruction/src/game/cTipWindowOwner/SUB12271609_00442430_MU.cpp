// cSC4TutorialUIWinProc_00442430::HighlightArea (00442430), declared so in the matched caller 00444480; interface names from the
// class tables, member names inferred. The meaning of the task_00442430 types 4 and 0x10 is unknown.
#define V4_00442430(n) virtual void vfn_0x##n##0(); virtual void vfn_0x##n##4(); virtual void vfn_0x##n##8(); virtual void vfn_0x##n##c();
typedef unsigned int uint32_t;

// smart pointer; the copy assignment is out of line (0x0054DB10)
template <class T> class cRZAutoRefCount
{
public:
    cRZAutoRefCount() : mObject_00442430(0) {}
    cRZAutoRefCount(T *object) : mObject_00442430(object) { if (mObject_00442430) mObject_00442430->AddRef(); }
    ~cRZAutoRefCount() { if (mObject_00442430) mObject_00442430->Release(); }
    cRZAutoRefCount &operator=(const cRZAutoRefCount &other);
    T *operator->() const { return mObject_00442430; }
    operator T *() const { return mObject_00442430; }
    T **AsPPObj() { Clear(); return &mObject_00442430; }
    void Clear()
    {
        if (mObject_00442430)
        {
            T *object = mObject_00442430;
            mObject_00442430 = 0;
            object->Release();
        }
    }
private:
    T *mObject_00442430;
};

struct cRZRect { int left, top, right, bottom; };

class cIGZUnknown
{
public:
    virtual bool QueryInterface(uint32_t riid, void **object) = 0;
    virtual uint32_t AddRef() = 0;
    virtual uint32_t Release() = 0;
};
class cIGZWin;
class cIGZWinMgr : public cIGZUnknown
{
public:
    virtual cIGZWin *GetMainWindow() = 0;          // +0x0c
};
class cIGZWin : public cIGZUnknown
{
public:
    virtual void vfn_0x0c_00442430(); virtual void vfn_0x10_00442430(); virtual void vfn_0x14_00442430();
    virtual cIGZWinMgr *GetWindowManager() = 0;    // +0x18
    virtual void vfn_0x1c_00442430();
    V4_00442430(2) V4_00442430(3) V4_00442430(4)
    virtual void vfn_0x50_00442430(); virtual void vfn_0x54_00442430(); virtual void vfn_0x58_00442430();
    virtual bool PullToFront() = 0;                // +0x5c
    V4_00442430(6) V4_00442430(7) V4_00442430(8)
    virtual void vfn_0x90_00442430();
    virtual bool GetChildAsRecursive(uint32_t id, uint32_t interfaceID, void **child) = 0;   // +0x94
    virtual void vfn_0x98_00442430(); virtual void vfn_0x9c_00442430(); virtual void vfn_0xa0_00442430();
    virtual int GetW() = 0;                        // +0xa4
    virtual int GetH() = 0;                        // +0xa8
    virtual void vfn_0xac_00442430();
    V4_00442430(b)
    virtual void vfn_0xc0_00442430();
    virtual bool GetAreaAbsolute(cRZRect &area) = 0;   // +0xc4
    virtual void vfn_0xc8_00442430(); virtual void vfn_0xcc_00442430();
    V4_00442430(d)
    virtual bool GZWinMoveTo(int x, int y) = 0;    // +0xe0
    virtual void vfn_0xe4_00442430(); virtual void vfn_0xe8_00442430(); virtual void vfn_0xec_00442430();
    V4_00442430(f) V4_00442430(10)
    virtual void vfn_0x110_00442430();
    virtual bool ShowWindow() = 0;                 // +0x114
    virtual bool HideWindow() = 0;                 // +0x118
};
class cIGZWinBtn_00442430 : public cIGZUnknown                    // interface id 0x8810
{
public:
    virtual void vfn_0x0c_00442430();
    V4_00442430(1) V4_00442430(2) V4_00442430(3) V4_00442430(4) V4_00442430(5) V4_00442430(6) V4_00442430(7) V4_00442430(8) V4_00442430(9) V4_00442430(a)
    virtual void Flash(uint32_t count, uint32_t interval) = 0;   // +0xb0
};
class cSC4TutorialTask_00442430 : public cIGZUnknown
{
public:
    virtual void vfn_0x0c_00442430();
    V4_00442430(1) V4_00442430(2) V4_00442430(3)
    virtual void vfn_0x40_00442430(); virtual void vfn_0x44_00442430();
    virtual int GetCount();                        // +0x48
    virtual void vfn_0x4c_00442430();
    virtual int GetTaskType();                     // +0x50
};
class cIGZMessage2Standard_00442430;
class cIGZWinProc_00442430 : public cIGZUnknown { public: virtual bool DoWinProcMessage_00442430(void *window, void *message) = 0; };
class cIGZMessageTarget2_00442430 : public cIGZUnknown { public: virtual bool DoMessage(cIGZMessage2Standard_00442430 *message) = 0; };
class cSC4TutorialUIWinProcBase_00442430 : public cIGZUnknown
{
public:
    virtual void vfn_0x0c_00442430(); virtual void vfn_0x10_00442430(); virtual void vfn_0x14_00442430(); virtual void vfn_0x18_00442430();
    virtual void ShowUIHintsForUsers_00442430();            // +0x1c
    virtual void HandleCatalogView_00442430();              // +0x20
    virtual cSC4TutorialTask_00442430 *GetCurrentTask_00442430();    // +0x24
};
class cSC4TutorialUIWinProcRoot_00442430 : public cSC4TutorialUIWinProcBase_00442430 { protected: uint32_t mRefCount; };
class cSC4TutorialUIWinProc_00442430 : public cSC4TutorialUIWinProcRoot_00442430, public cIGZWinProc_00442430, public cIGZMessageTarget2_00442430
{
public:
    void HighlightArea(int left, int top, int right, int bottom);
private:
    char pad_0x10[8];
    cRZAutoRefCount<cIGZWin> mCurrentArrow;          // +0x18
    cRZAutoRefCount<cIGZWin> mRightArrow;            // +0x1c
    cRZAutoRefCount<cIGZWin> mLeftArrow;             // +0x20
};

#pragma code_seg(".text$00442430")
// shows an arrow window (loaded by LoadArrow 0x00441B50) above and beside the area, on the side with more room in the main window,
// and flashes its button
void cSC4TutorialUIWinProc_00442430::HighlightArea(int left, int top, int right, int)
{
    if (mCurrentArrow)
        mCurrentArrow->HideWindow();
    mCurrentArrow.Clear();
    if (!mRightArrow || !mLeftArrow)
        return;

    cRZAutoRefCount<cSC4TutorialTask_00442430> task_00442430(GetCurrentTask_00442430());
    int taskType = task_00442430->GetTaskType();
    if ((taskType == 4 && task_00442430->GetCount()) || taskType == 0x10)
    {
        cRZRect area;
        mRightArrow->GetWindowManager()->GetMainWindow()->GetAreaAbsolute(area);
        int x;
        if (left + right < area.left + area.right)
        {
            x = right;
            mCurrentArrow = mRightArrow;
        }
        else
        {
            mCurrentArrow = mLeftArrow;
            x = left - mCurrentArrow->GetW();
        }
        int y = top - mCurrentArrow->GetH();
        int arrowIndex = mCurrentArrow != mRightArrow;
        cRZAutoRefCount<cIGZWinBtn_00442430> button;
        mCurrentArrow->GetChildAsRecursive(0xea496354 + arrowIndex, 0x8810, (void **)button.AsPPObj());
        if (button)
        {
            button->Flash(0x7fffffff, 200);
            mCurrentArrow->GZWinMoveTo(x, y);
        }
        if (mCurrentArrow)
        {
            mCurrentArrow->PullToFront();
            mCurrentArrow->ShowWindow();
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
