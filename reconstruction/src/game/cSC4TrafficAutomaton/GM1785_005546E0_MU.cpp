#include "cSC4TrafficAutomaton.h"

struct OD_005546E0 {
    float a0, a4; int a8, ac; float a10; float a14, a18, a1c, a20, a24, a28, a2c; int a30, a34; float a38;
    unsigned char b3c;
    char pad_0x3d[3];
    float a40, a44; int a48, a4c, a50, a54, a58; float a5c;
    unsigned char FUN_0054e380();
};
extern int DAT_00a952e0_005546E0;
struct EM_005546E0 { int FUN_00554160(int, int, int, void *); };
class cSC4TrafficAutomataManager
{
public:
    char pad_0x000[0xab8];
    EM_005546E0 em;
};
struct PS_005546E0 { int FUN_00584250(OD_005546E0 *, int); };
int FUN_00585110_005546E0();
struct ARC_005546E0 { unsigned FUN_0054db10(void *); };
#pragma code_seg(".text$005546E0")
bool cSC4TrafficAutomaton::HandleEnterState(tAutomataState *state)
{
    if (state) {
        switch (state->stateType) {
        case 0x1e:
            SetSpeed(0.0f, 0.5f);
            break;
        case 0x10: {
            tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(state);
            cISC4Occupant *occupant = AsOccupant();
            cSC4TrafficAutomataManager *manager = GetTrafficAutomataManager();
            drive->trafficEffect = reinterpret_cast<cSC4TrafficEffect *>(manager->em.FUN_00554160(0, 0, 5, occupant));
            drive->particleSystem = reinterpret_cast<cSC4DynamicParticleSystem *>(FUN_00585110_005546E0());
            if (drive->particleSystem) {
                OD_005546E0 d;
                d.FUN_0054e380();
                d.a0 = position.x;
                d.a4 = position.z;
                d.a10 = position.y;
                d.a14 = 0.0f;
                d.a18 = 0.0f;
                d.a1c = 0.0f;
                d.a20 = 1.0f;
                d.a24 = 1.0f;
                d.a28 = 1.0f;
                d.a2c = 1.0e-7f;
                d.a38 = 0.0f;
                d.b3c = 0;
                d.a5c = 0.0f;
                d.a40 = 0.0f;
                d.a44 = 0.0f;
                drive->particle = reinterpret_cast<cSC4DynamicParticle *>(reinterpret_cast<PS_005546E0 *>(drive->particleSystem)->FUN_00584250(&d, 0));
            }
            SetAutomataFlag(0x40, false);
            route.clear();
            lookahead.clear();
            cSC4Automaton::HandleEnterState(state);
            if (networkOccupant && networkOccupant->HasAnyNetworkFlag(0x403c1004)) {
                if (networkOccupant->HasNetworkFlag(0x80000))
                    reinterpret_cast<ARC_005546E0 *>(&drive->lastFlaggedOccupant)->FUN_0054db10(&networkOccupant);
                drive->offRoad = false;
                // the float -1, "not given"; copied as an integer, like the original does
                reinterpret_cast<int &>(drive->commandTimes[4]) = DAT_00a952e0_005546E0;
            }
            break;
        }
        }
    }
    return cSC4Automaton::HandleEnterState(state);
}
#pragma code_seg()
