#include "cIGZBuffer.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinBMP.h"
#include "cIGZWinFlatRect.h"
#include "cIGZWinText.h"
#include "cISC4NetworkManager.h"
#include "cISC4NetworkTool.h"
#include "cSC4WinLotConfigurationEditor.h"

namespace SL { cISC4NetworkManager *NetworkManager(); }   // 0x00602680
extern cIGZGraphicSystem *gGraphicSystem_0047B890;   // 0x00B43C9C
void InitAlphaSystem(const cGZBufferColorType &format);   // 0x00985D40

#pragma code_seg(".text$0047B890")
void cSC4WinLotConfigurationEditor::PostInit()
{
	if (!lotImage)
	{
		GetChildAs(0x692352b5, 0xc12cea13, lotImage.AsPPVoid());
		lotImage->AsIGZWin()->SetFlag(0x200000, true);
		lotImage->SetWinBMPFlag(2, 1);

		cIGZBuffer *image = 0;
		if (gGraphicSystem_0047B890->CreateBuffer(&image))
		{
			image->Init(lotImage->AsIGZWin()->GetW(), lotImage->AsIGZWin()->GetH(), cGZBufferColorType(3, 16));
			lotImage->SetBMP(image);
			InitAlphaSystem(image->GetColorType());
			image->Release();
		}
	}

	cIGZWinFlatRect *child = 0;
	if (GetChildAs(0x6946da25, 0xc2afa76f, (void **)&child))
	{
		child->AsIGZWin()->SetFlag(0x200000, true);
		child->Release();
	}

	if (!statusText)
		GetChildAs(0x29235446, 0x212cdc1f, statusText.AsPPVoid());

	if (!streetTool)
	{
		streetTool = SL::NetworkManager()->GetNetworkTool(3, true);
		streetTool->AddRef();
		streetTool->Init();
	}
	if (!roadTool)
	{
		roadTool = SL::NetworkManager()->GetNetworkTool(0, true);
		roadTool->AddRef();
		roadTool->Init();
	}
}
#pragma code_seg()
