// Fills the list of travel points up to ten entries: from the shared route, the boat's own route, or by
// looking for a navigable neighbour cell without another boat. At the first blocked direction it drops the last five or
// three points, or all of them if there are at most three, and tries again (up to 15 times).
#include <vector>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct TravelPoint { int x; int z; unsigned char flags; int dir; };
struct sCellStep { short x; short z; int pad[2]; };
struct cSC4CompressedRouteReader { char GetNext(sCellStep* out); char pad[0x18]; };
struct cISC4Occupant { V16 V4 V1 V1 virtual bool IsOccupantGroup(unsigned long group); };   // +0x58
struct cISC4City {
  V64 V16 V4 V4 V4 V1
  virtual int CellCountX();                                              // +0x174
  virtual int CellCountZ();
  virtual void PositionToCell(float x, float z, int* cellX, int* cellZ);  // +0x17c
};
struct cS3DVector3 {
  float x, y, z;
  cS3DVector3(float a, float b, float c) : x(a), y(b), z(c) {}
  cS3DVector3(const cS3DVector3& o) : x(o.x), y(o.y), z(o.z) {}
};
struct cSC4Watercraft;
struct cSC4WatercraftManager { cSC4Watercraft* CollisionDetection(cSC4Watercraft* boat, cS3DVector3 offset, float scale); };   // 0x005690D0, the boat it would hit
class cISC4Lot;
struct cISTESurfaceWater { V4 V4 virtual bool IsNavigable(long x, long z, int draft, cISC4Lot* lot); };   // +0x20
extern cISC4City* DAT_00b43cec;
extern cISTESurfaceWater* DAT_00b43cf0;
extern cSC4WatercraftManager* DAT_00b43d50;
class cISC4AutomataController;
struct tBehaviorTemplate;
struct cSC4Watercraft {
  V4 V1
  virtual cISC4Occupant* AsOccupant();                                   // +0x14
  V16 V16 V4 V4 V4 V1 V1
  virtual void PushState(unsigned long state, cISC4AutomataController* controller, float, bool,
    unsigned long, unsigned long, const tBehaviorTemplate* behavior);     // +0xd0
  char pad4[0x3c];
  cS3DVector3 position;                                                  // +0x40
  char pad4c[0x278 - 0x4c];
  int startOffset;
  char routeStarted; char useOwnRoute;
  char pad27e[0x28c - 0x27e];
  cSC4CompressedRouteReader ownRoute;
  std::vector<TravelPoint> travelPoints;
  char pad2b0[0x328 - 0x2b0];
  cSC4CompressedRouteReader sharedRoute;
  char useSharedRoute;
  int Assist_PickInitialDir();                      // 0x00567FD0, 0 to 7
  // 0x00566F60: straight on first, then one, two and three steps to either side, then back.
  // codegen-only: the bodies of this function and of Assist_DirIntoCell have to be visible to the caller below.
  // The result can be negative (dir 0, attempt 2): then no direction bit is set and Assist_DirIntoCell does not move.
  void Assist_PickNewDir(int attempt, int dir, int& pick)
  {
    switch (attempt)
    {
    case 0: pick = dir; break;
    case 1: pick = dir + 1; break;
    case 2: pick = dir - 1; break;
    case 3: pick = dir + 2; break;
    case 4: pick = dir - 2; break;
    case 5: pick = dir + 3; break;
    case 6: pick = dir - 3; break;
    case 7: pick = dir + 4; break;
    }
    pick = pick % 8;
  }
  void Assist_DirIntoCell(int dir, int& x, int& z);
  char Engine_AIPickLocation();
};
#pragma code_seg(".text$00567000")
void cSC4Watercraft::Assist_DirIntoCell(int dir, int& x, int& z)
{
	switch (dir)
	{
	case 0:
		--x;
		--z;
		return;
	case 2:
		++x;
	case 1:
		--z;
		return;
	case 3:
		++x;
		return;
	case 4:
		++x;
		++z;
		return;
	case 6:
		--x;
	case 5:
		++z;
		return;
	case 7:
		--x;
	default:
		return;
	}
}
#pragma code_seg(".text$00570620")
char cSC4Watercraft::Engine_AIPickLocation()
{
    int pick = -1;
    int attempt = 0;
    int dir, x, z;
    char ok;
    do
    {
        ++attempt;
        ok = 1;
        if (travelPoints.size() < 1)
        {
            dir = Assist_PickInitialDir();
            DAT_00b43cec->PositionToCell(position.x, position.z, &x, &z);
        }
        else
        {
            dir = travelPoints.back().dir;
            x = travelPoints.back().x;
            z = travelPoints.back().z;
        }
        if (x < 0 || x >= DAT_00b43cec->CellCountX() || z < 0 || z >= DAT_00b43cec->CellCountZ())
        {
            break;
        }
        int missing = 10 - travelPoints.size();
        for (int j = 0; j < missing; j++)
        {
            if (useSharedRoute)
            {
                sCellStep step;
                if (sharedRoute.GetNext(&step))
                {
                    TravelPoint point;
                    point.x = step.x;
                    point.z = step.z;
                    point.flags = 0;
                    point.dir = -1;
                    travelPoints.push_back(point);
                }
                else
                {
                    PushState(0x49, 0, -1.0f, false, 0, 0, 0);
                }
            }
            else
            {
                if (useOwnRoute)
                {
                    if (!routeStarted)
                    {
                        routeStarted = 1;
                        for (int k = 0; k < startOffset; k++)
                        {
                            sCellStep skip;
                            ownRoute.GetNext(&skip);
                        }
                    }
                    sCellStep step;
                    if (ownRoute.GetNext(&step))
                    {
                        TravelPoint point;
                        point.x = step.x;
                        point.z = step.z;
                        point.flags = 0;
                        point.dir = -1;
                        travelPoints.push_back(point);
                        startOffset++;
                    }
                    else
                    {
                        if (travelPoints.size() == 0 && ok)
                        {
                            return 0;
                        }
                    }
                }
                else
                {
                    int draft;
                    if (AsOccupant()->IsOccupantGroup(0x4414))
                    {
                        draft = 3;
                    }
                    else
                    {
                        draft = AsOccupant()->IsOccupantGroup(0x4413) ? 2 : 1;
                    }
                    int i;
                    for (i = 0; i < 8; i++)
                    {
                        Assist_PickNewDir(i, dir, pick);
                        if (dir == (pick + 4) % 8)
                        {
                            continue;
                        }
                        if (!travelPoints.empty())
                        {
                            // codegen-only: the three byte locals and "> 0"; known only from the bytes
                            unsigned char flags = travelPoints.back().flags;
                            unsigned char mask = 1 << (unsigned char)pick;
                            unsigned char visited = mask & flags;
                            if (visited > 0)
                            {
                                continue;
                            }
                        }
                        // codegen-only: the manager is read before the two calls; known only from the bytes
                        cSC4WatercraftManager* manager = DAT_00b43d50;
                        int nx = x;
                        int nz = z;
                        Assist_DirIntoCell(pick, nx, nz);
                        if (DAT_00b43cf0->IsNavigable(nx, nz, draft, 0) &&
                        manager->CollisionDetection(this, cS3DVector3(0, 0, 0), (float)draft) == 0)
                        {
                            TravelPoint point;
                            x = nx;
                            point.x = nx;
                            z = nz;
                            point.z = nz;
                            dir = pick;
                            point.dir = pick;
                            point.flags = 0;
                            travelPoints.push_back(point);
                            goto nextPoint;
                        }
                        if (ok)
                        {
                            ok = 0;
                            if (travelPoints.size() > 5)
                            {
                                travelPoints.pop_back();
                                travelPoints.pop_back();
                                travelPoints.pop_back();
                                travelPoints.pop_back();
                                travelPoints.pop_back();
                            }
                            else
                            {
                                if (travelPoints.size() > 3)
                                {
                                    travelPoints.pop_back();
                                    travelPoints.pop_back();
                                    travelPoints.pop_back();
                                }
                                else
                                {
                                    travelPoints.clear();
                                }
                            }
                            if (!travelPoints.empty())
                            {
                                travelPoints.back().flags |= (unsigned char)(1 << (unsigned char)travelPoints.back().dir);
                                // codegen-only: [size() - 1] and not back(); known only from the bytes
                                x = travelPoints[travelPoints.size() - 1].x;
                                z = travelPoints[travelPoints.size() - 1].z;
                            }
                            goto nextPoint;
                        }
                    }
                    if (ok)
                    {
                        return 0;
                    }
                }
            }
        nextPoint:
            ;
        }
        if (ok)
        {
            return 1;
        }
    }
    while (attempt < 15);
    return 1;
}

#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// merge-into: src/game/cSC4Watercraft/GM413_00567000_M.cpp
// merge-vas: 00570620
