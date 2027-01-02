#include "cISC4City.h"
#include "cSC4TrafficAutomaton.h"

struct Sl684_00550760
{
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool StartSound(int32_t type);   // +0x14, cISC4AEMSEvents
    virtual bool EndSound(int32_t type);     // +0x18
};
struct LeaderRef_00550760 { int F(int); };   // 0x005447B0, the assignment of a pointer to cRZAutoRefCount; known only from the bytes

extern float DAT_00b2293c_00550760;
extern cISC4City *DAT_00b43cec_00550760;
Sl684_00550760 *FUN_00602640_00550760();

// The copy assignment of cRZAutoRefCount with the test for the same object, which the program has here (0x00550760). The one in the shared header has no test.
inline void Assign(cRZAutoRefCount<cISC4PathInfo> &to, const cRZAutoRefCount<cISC4PathInfo> &from)
{
    if (&from != &to)
        to = from.p;
}

#pragma code_seg(".text$00550760")
// Puts the automaton on a path of a piece of the network. Without `points` it takes the path with that key; when there is none, it has no path afterwards.
void cSC4TrafficAutomaton::SetPath(cISC4NetworkOccupant *occupant, uint32_t newKey, const cISC4PathInfo::tPathPoints *points, bool keepPosition)
{
    cRZAutoRefCount<cISC4PathInfo> info;
    cRZAutoRefCount<cISC4NetworkOccupant> oldOccupant(networkOccupant);
    uint32_t oldKey = GetPathKey();
    networkOccupant = occupant;
    if (occupant)
    {
        cISC4PathInfo *paths = networkOccupant->GetPathInfo();
        if (paths)
        {
            info = paths;
            if (!points)
                points = paths->GetPath(newKey, 0);
        }
    }
    if (points && info)
    {
        pathKey = newKey;
        Assign(pathInfo, info);
        path = points;
        cS3DVector3 from(DAT_00b2293c_00550760);
        cS3DVector3 to(DAT_00b2293c_00550760);
        pathPointIndex = 0;
        if (keepPosition)
        {
            SetAutomataFlag(4, false);
        }
        else
        {
            from = (*points)[0];
            OffsetPathPoint(from);
            if (!info->UseElevation())
                from.y = networkOccupant->GetAltitude(from.x, from.z);
            to = (*path)[1];
            OffsetPathPoint(to);
            if (!info->UseElevation())
                to.y = networkOccupant->GetAltitude(to.x, to.z);
            cS3DVector3 newDirection = to - from;
            newDirection *= 1.0f / newDirection.Length();
            MoveTo(&from, &newDirection);
            SetDestination(to);
        }
    }
    else
    {
        path = 0;
        pathInfo = 0;
        pathPointIndex = 0;
    }
    if (networkOccupant != oldOccupant)
    {
        // The interface 0x8a4bd52b is there on pieces with the flag 0x80000 only.
        cRZAutoRefCount<cIGZUnknown> oldTunnel;
        cRZAutoRefCount<cIGZUnknown> newTunnel;
        if (networkOccupant && networkOccupant->HasNetworkFlag(0x80000))
            networkOccupant->QueryInterface(0x8a4bd52b, reinterpret_cast<void **>(newTunnel.AsPPObj()));
        if (oldOccupant && oldOccupant->HasNetworkFlag(0x80000))
            oldOccupant->QueryInterface(0x8a4bd52b, reinterpret_cast<void **>(oldTunnel.AsPPObj()));
        if (newTunnel && !oldTunnel)
        {
            SetOpacity(0.0f, 0.8f);
            if (FindState(0x10))
                FUN_00602640_00550760()->StartSound(0xe);
        }
        else if (oldTunnel)
        {
            SetOpacity(1.0f, 0.1f);
            if (FindState(0x10))
                FUN_00602640_00550760()->EndSound(0xe);
        }
    }
    cISC4TrafficNetworkMap *network = DAT_00b43cec_00550760->GetTrafficNetwork();
    if (network)
    {
        if (oldOccupant)
            network->ExitNetwork(this, oldOccupant, oldKey);
        if (networkOccupant)
        {
            ReturnToDefaultSpeed();
            network->EnterNetwork(this, networkOccupant);
            if (GetDetectCollisions())
                reinterpret_cast<LeaderRef_00550760 *>(&leader)->F(reinterpret_cast<int>(FindLeader()));
        }
    }
}
#pragma code_seg()
