// flags: o1
// cGZWinHTML's answer to a finished document request. The method overrides the message target base at +0xDC, so `this` arrives adjusted.
#include "cGZWinHTML.h"
#include "cIGZMessage2Standard.h"

struct cDocumentData
{
	char pad_0x00[0x30];
	std::string text;                          // +0x30
};

enum { kMSG_DocumentAnswer = 0x75758483 };

#pragma code_seg(".text$008FBFE5")
bool cGZWinHTML::DoMessage(cIGZMessage2 *message)
{
	if (message->GetType() == kMSG_DocumentAnswer)
	{
		cIGZMessage2Standard *standard = static_cast<cIGZMessage2Standard *>(message);
		bool hasDocument = standard->GetData2() != 0;
		standard->GetVoid1();
		cDocumentData *data = static_cast<cDocumentData *>(standard->GetVoid3());
		if (hasDocument)
		{
			if (documentState == kLoading)
			{
				if (data->text.size() == 0 || InternalSetDocument(data->text, newURL.GetFullURL()))
				{
					documentState = kLoaded;
					cGZMessage msg;
					msg.data2 = documentState;
					msg.data3 = 1;
					msg.type = kMessageStateChanged;
					msg.data1 = reinterpret_cast<uint32_t>(static_cast<cIGZWin *>(this));
					SendMsg(notificationTarget, msg);
					InvalidateSelf();
				}
			}
			return true;
		}
		else
		{
			if (documentState == kLoading)
			{
				if (document)
					documentState = kLoaded;
				else
					documentState = kNotLoaded;
				cGZMessage msg;
				msg.data2 = documentState;
				msg.data3 = 1;
				msg.type = kMessageStateChanged;
				msg.data1 = reinterpret_cast<uint32_t>(static_cast<cIGZWin *>(this));
				SendMsg(notificationTarget, msg);
				InvalidateSelf();
			}
			return true;
		}
	}
	return false;
}
#pragma code_seg()
