#include "cIGZMessageServer.h"
#include "cIGZMessageTarget.h"
#include "gzcom.h"
#include "SC4MessageIDs.h"
struct Sub74_004929F0 : cIGZUnknown { void Shutdown(); };
struct SubBC_004929F0 : cIGZUnknown { void Shutdown(); };
struct PtrVec_004929F0 { int *b, *e; int *begin() { return b; } int *end() { return e; } int *Erase(int *f, int *l); void clear() { Erase(begin(), end()); } };
extern cIGZMessageServer *DAT_00b43ccc_004929F0;
cIGZMessageServer *FUN_00602600_004929F0();
void FUN_0048eea0_004929F0(void *, PtrVec_004929F0 *, int *);
struct C004929F0_004929F0 : cIGZMessageTarget {
    int m4;
    char m8; char m9; char pad_u1[2]; int mc;
    cIGZUnknown *m10; cIGZUnknown *m14; int m18; cIGZUnknown *m1c;
    char pad_0x20[0x54 - 0x20];
    cIGZUnknown *m54, *m58, *m5c, *m60, *m64, *m68, *m6c, *m70;
    Sub74_004929F0 *m74;
    char pad_0x78[0xbc - 0x78];
    SubBC_004929F0 *mbc;
    char pad_0xc0[0xd0 - 0xc0];
    char md0[0x14];
    PtrVec_004929F0 me4;
    bool Shutdown();
};
#pragma code_seg(".text$004929F0")
bool C004929F0_004929F0::Shutdown()
{
    if (m8)
    {
        if (m74) { m74->Shutdown(); m74->Release(); m74 = 0; }
        if (mbc) { mbc->Shutdown(); mbc->Release(); mbc = 0; }
        if (m1c) { m1c->Release(); m1c = 0; }
        if (m70) { m70->Release(); m70 = 0; }
        if (m6c) { m6c->Release(); m6c = 0; }
        if (m68) { m68->Release(); m68 = 0; }
        if (m54) { m54->Release(); m54 = 0; }
        if (m14) { m18 = 0; m14->Release(); m14 = 0; }
        if (m10) { m10->Release(); m10 = 0; }
        int zero = 0;
        FUN_0048eea0_004929F0(md0, &me4, &zero);
        cIGZMessageServer *ms = DAT_00b43ccc_004929F0;
        if (m9)
        {
            m9 = 0;
            cIGZMessageServer *p = FUN_00602600_004929F0();
            if (p)
                p->RemoveNotification(this, 0xc0);
            if (ms)
            {
                ms->RemoveNotification(this, kSC4MessageCreateOccupant);
                ms->RemoveNotification(this, kSC4MessageDestroyOccupant);
                ms->RemoveNotification(this, kSC4MessageChangeOccupant);
                ms->RemoveNotification(this, kSC4MessageMoveOccupant);
                ms->RemoveNotification(this, 0xe99b3d4d);
                ms->RemoveNotification(this, kSC4MessageOccupantHighlightChange);
                ms->RemoveNotification(this, kSC4MessageMultipleViewChangeBegin);
                ms->RemoveNotification(this, kSC4MessageMultipleViewChangeEnd);
                ms->RemoveNotification(this, kSC4MessageViewZRChange2);
                ms->RemoveNotification(this, kSC4MessageViewZRChange3);
                ms->RemoveNotification(this, kSC4MessageViewTChange2);
                ms->RemoveNotification(this, kSC4MessagePostViewInit);
                ms->RemoveNotification(this, kSC4MessageInsertOccupant);
                ms->RemoveNotification(this, kSC4MessageRemoveOccupant);
                ms->RemoveNotification(this, kSC4MessageShowOccupant);
                ms->RemoveNotification(this, kSC4MessagePostViewFilterChange);
                ms->RemoveNotification(this, kSC4MessageBuildingCompletionChange);
                ms->RemoveNotification(this, kSC4MessageBuildingVisualStateChange);
                ms->RemoveNotification(this, kSC4MessagePropStateChange);
                ms->RemoveNotification(this, kSC4MessageDeferOccupantOperations);
                ms->RemoveNotification(this, 0xc9da96ea);
                ms->RemoveNotification(this, 0xba44eb51);
                ms->RemoveNotification(this, kSC4MessageMouseScrollBegin);
                ms->RemoveNotification(this, kSC4MessageMouseScrollEnd);
                ms->RemoveNotification(this, 0xc9f775bb);
            }
        }
        if (ms)
        {
            ms->RemoveNotification(this, kSC4MessagePostCityInit);
            ms->RemoveNotification(this, kSC4MessagePreSave);
            ms->RemoveNotification(this, kSC4MessagePostSave);
        }
        if (m58) { m58->Release(); m58 = 0; }
        if (m64) { m64->Release(); m64 = 0; }
        if (m60) { m60->Release(); m60 = 0; }
        if (m5c) { m5c->Release(); m5c = 0; }
        me4.clear();
        m8 = 0;
    }
    return true;
}
#pragma code_seg()
