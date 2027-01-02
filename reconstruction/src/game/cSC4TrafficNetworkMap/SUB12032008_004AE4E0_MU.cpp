#include "SC4MessageIDs.h"
#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4OccupantManager.h"
#include "cSC4TrafficNetworkMap.h"

void *G20NewArray_004AE4E0(unsigned);
extern cISC4City *g_pWM_004AE4E0;
extern SC4ViewUtilities *g_a44_004AE4E0;
extern cISC4OccupantManager *g_a48_004AE4E0;

// The two filters as the constructors leave them; their class tables are data of the program.
struct FltBase_004AE4E0 { void *vt0; void *vt1; int ref; FltBase_004AE4E0(); void *operator new(unsigned n) { return G20NewArray_004AE4E0(n); } };
extern "C" char PTR_FUN_00a8fe14, PTR_FUN_00a8fdfc, PTR_FUN_00a8fe48, PTR_FUN_00a8fe30_004AE4E0;
struct FltA_004AE4E0 : FltBase_004AE4E0 { FltA_004AE4E0() { vt0 = &PTR_FUN_00a8fe14; vt1 = &PTR_FUN_00a8fdfc; } };            // cTrafficNetworkFilter_NetworkMap
struct FltB_004AE4E0 : FltBase_004AE4E0 { FltB_004AE4E0() { vt0 = &PTR_FUN_00a8fe48; vt1 = &PTR_FUN_00a8fe30_004AE4E0; } };   // cStoplightPropFilter

extern cIGZMessageServer2 *g_pMsg_004AE4E0;
cIGZMessageServer2 *G19A_004AE4E0();   // 0x00602600, SL::ATM() in the Mac build, probably the timers for animations; the type stands in for it

#pragma code_seg(".text$004AE4E0")
bool cSC4TrafficNetworkMap::Init()
{
	if (!initialized)
	{
		initialized = true;
		cellCountX = g_pWM_004AE4E0->CellCountX();
		cellCountZ = g_pWM_004AE4E0->CellCountZ();
		for (rowShift = 1; rowShift < 32; rowShift++)
			if ((1 << rowShift) == cellCountX)
				break;
		if (!tiles)
		{
			int count = cellCountX * cellCountZ;
			tiles = (TileInfo **)G20NewArray_004AE4E0(count * 4);
			for (int i = 0; i < count; i++)
				tiles[i] = 0;
		}
		if (!view)
			view = g_a44_004AE4E0;
		if (!occupantManager)
		{
			occupantManager = g_a48_004AE4E0;
			occupantManager->AddRef();
		}
		if (!networkFilter)
		{
			networkFilter = (cISC4OccupantFilter *)new FltA_004AE4E0;
			networkFilter->AddRef();
		}
		if (!stoplightFilter)
		{
			stoplightFilter = (cISC4OccupantFilter *)new FltB_004AE4E0;
			stoplightFilter->AddRef();
		}
		cIGZMessageServer2 *server = g_pMsg_004AE4E0;
		if (server)
		{
			server->AddNotification(this, kSC4MessageViewZRChange3);
			server->AddNotification(this, kSC4MessageViewTChange3);
			server->AddNotification(this, kSC4MessageInsertOccupant);
			server->AddNotification(this, kSC4MessageNetworkOccupantUsableChange);
			server->AddNotification(this, kSC4MessageRemoveOccupant);
			server->AddNotification(this, 0x69247dc7);
			server->AddNotification(this, kSC4MessagePostCityInit);
			server->AddNotification(this, kSC4MessageMouseScrollBegin);
			server->AddNotification(this, kSC4MessageMouseScrollEnd);
		}
		cIGZMessageServer2 *timers = G19A_004AE4E0();
		if (timers)
			timers->AddNotification(this, 0xc0);
		if (isLoaded)
			InitializeTunnelPaths();
	}
	return true;
}
