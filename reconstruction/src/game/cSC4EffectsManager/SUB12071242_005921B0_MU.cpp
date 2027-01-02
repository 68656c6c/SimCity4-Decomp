#include <vector>
struct EM59_005921B0 { char pad_u1[0x1b4]; char busy; char pad_0x1b5[0xb94 - 0x1b5]; void** fx; char pad_0xb98[0xba0 - 0xb98];
    std::vector<unsigned long> pend; std::vector<unsigned long> act; void Update_005921B0(void* f, int x); void ActivateNewVisualEffects(); };
#pragma code_seg(".text$005921B0")
void EM59_005921B0::ActivateNewVisualEffects()
{
    if (!busy) {
        int tries = 10;
        while (!pend.empty()) {
            if (tries-- <= 0) break;
            int off = act.size();
            act.insert(act.end(), pend.begin(), pend.end());
            pend.clear();
            for (std::vector<unsigned long>::iterator p = act.begin() + off; p != act.end(); ++p)
                Update_005921B0(fx[*p], 1);
        }
    }
}
#pragma code_seg()
