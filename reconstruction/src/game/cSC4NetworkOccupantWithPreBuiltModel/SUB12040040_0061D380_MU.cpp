#include <string.h>
#include "SC4Rect.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4NetworkManager.h"
#include "cISC4PathInfo.h"
#include "cISCResExemplar.h"
#include "cSC4NetworkOccupant.h"

extern cIGZPersistResourceManager *DAT_00b45254;
namespace SL { cISC4NetworkManager *NetworkManager(); }   // 0x00602680
template <> SC4Rect<float>::SC4Rect(const float &newLeft, const float &newTop, const float &newRight, const float &newBottom);   // 0x00466590, called here

#pragma code_seg(".text$0061D380")
cISC4PathInfo *cSC4NetworkOccupantWithPreBuiltModel::GetPathInfo()
{
	if (!pathInfo)
	{
		cISC4PathInfo *resource = 0;
		cISCResExemplar *exemplar = GetResExemplar();
		if (!exemplar)
			return 0;
		cGZPersistResourceKey key(0, 0, 0);
		exemplar->GetKey(key);
		exemplar->AsISCPropertyHolder();	// the original does not use the result
		key.type = 0x296678f7;
		key.group = 0xa966883f;
		if (pathIDOverride)
			key.instance = pathIDOverride;
		key.instance = SL::NetworkManager()->MapPath(key.instance);
		DAT_00b45254->GetResource(key, 0xa9667793, (void **)&resource, 0, 0);
		if (resource)
		{
			if (!resource->UseElevation())
			{
				cISC4PathInfo *copy = resource->Clone();
				if (copy)
				{
					copy->SetUseElevationFlag(true);
					resource->Release();
					resource = copy;
				}
			}
			cISC4PathInfo *paths = resource->CreateTransformedCopy(this);
			resource->Release();
			if (paths)
			{
				if (pathIDOverride)
				{
					SC4Rect<float> cell(corners[0].x, corners[0].z, corners[2].x, corners[2].z);
					cISC4PathInfo *moved = paths->OffsetAndScissor(pathOffsetX, 0.0f, pathOffsetZ, cell);
					paths->Release();
					paths = moved;
				}
				pathInfo = paths;
				if (paths && !HasNetworkFlag(0x100000))
					pathInfo->RemoveWrongWayPaths(this);
			}
		}
		if (pathInfo)
		{
			pathInfo->VerifyPathEdges(this);
			memset(pathConnections, 0, sizeof(pathConnections));
			pathInfo->InitializeNetworkConnectionBitmap(this);
		}
	}
	return pathInfo;
}
#pragma code_seg()
