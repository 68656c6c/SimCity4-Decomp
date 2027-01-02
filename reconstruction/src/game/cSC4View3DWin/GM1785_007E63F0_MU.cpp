#include "cIGZMessageServer2.h"
#include "cISC4OccupantFilter.h"
#include "cRZMessage2Standard.h"
#include "cSC4View3DWin.h"
#include "SC4MessageIDs.h"

extern cIGZMessageServer2 *DAT_00b43ccc_007E63F0;

#pragma code_seg(".text$007E63F0")
bool cSC4View3DWin::SetCurrentViewFilterInfo(cSC4ViewFilterInformation &info)
{
	cRZAutoRefCount<cISC4OccupantFilter> previous(viewFilter);
	cIGZMessageServer2 *server = DAT_00b43ccc_007E63F0;
	cRZMessage2Standard *message = new cRZMessage2Standard;
	message->AddRef();
	message->SetType(kSC4MessagePreViewFilterChange);
	message->SetVoid1(&previous);
	message->SetVoid2(&info);
	server->MessageSend(message);
	message->Release();
	if (viewFilter != info.filter)
	{
		if (info.filter)
			info.filter->AddRef();
		if (viewFilter)
			viewFilter->Release();
		viewFilter = info.filter;
	}
	message = new cRZMessage2Standard;
	message->AddRef();
	message->SetType(kSC4MessagePostViewFilterChange);
	message->SetVoid1(&previous);
	message->SetVoid2(&info);
	server->MessageSend(message);
	message->Release();
	return true;
}
#pragma code_seg()
