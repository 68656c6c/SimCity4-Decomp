#include "cISC4VisualEffect.h"
#include "cSC4TrafficAutomaton.h"

struct EffMgr { bool Stop(int); };
class cSC4TrafficAutomataManager
{
public:
    char pad_0x000[0xab8];
    EffMgr eff;
};
struct PSys { void Delete(int); static void Shutdown(); };

#pragma code_seg(".text$005535D0")
bool cSC4TrafficAutomaton::HandleExitState(const tAutomataState *state)
{
    if (state)
    {
        int32_t type = state->stateType;
        if (type == 0xd)
        {
            ReturnToDefaultSpeed();
            SetAutomataFlag(0x10, false);
            SetAutomataFlag(0x20, false);
            return true;
        }
        if (type == 0x1e)
        {
            ReturnToDefaultSpeed();
            SetAutomataFlag(0x10, false);
            SetAutomataFlag(0x20, false);
            cSC4Automaton::HandleExitState(state);
            return true;
        }
        if (type == 0x10)
        {
            tAutomataStatePlayerDrive *drive = const_cast<tAutomataStatePlayerDrive *>(static_cast<const tAutomataStatePlayerDrive *>(state));
            if (!CheckAutomataFlag(1))
            {
                SetAutomataFlag(0x2000, false);
                SnapToPath();
            }
            if (drive->trafficEffect)
            {
                cSC4TrafficAutomataManager *manager = GetTrafficAutomataManager();
                if (manager)
                    manager->eff.Stop(reinterpret_cast<int>(drive->trafficEffect));
                drive->trafficEffect = 0;
            }
            if (drive->accident)
            {
                cSC4TrafficAutomataManager *manager = GetTrafficAutomataManager();
                if (manager)
                    manager->eff.Stop(reinterpret_cast<int>(drive->accident));
                drive->accident = 0;
            }
            if (drive->effect)
            {
                drive->effect->Stop(0);
                drive->effect->Release();
            }
            if (drive->particleSystem)
            {
                if (drive->particle)
                {
                    reinterpret_cast<PSys *>(drive->particleSystem)->Delete(reinterpret_cast<int>(drive->particle));
                    drive->particle = 0;
                }
                PSys::Shutdown();
                drive->particleSystem = 0;
            }
            return cSC4Automaton::HandleExitState(state);
        }
        else if (type == 0x15)
        {
            if (!CheckAutomataFlag(1))
                SnapToPath();
            return true;
        }
    }
    return cSC4Automaton::HandleExitState(state);
}
#pragma code_seg()
