#include "cIGZMessage2Standard.h"
#include "cSC4FireProtectionSimulator.h"

#pragma code_seg(".text$006AE070")
bool cSC4FireProtectionSimulator::DoMessage(cIGZMessage2 *message)
{
	cIGZMessage2Standard *standardMessage = static_cast<cIGZMessage2Standard *>(message);
	if (!cSC4ProtectionSimulator::DoMessage(message) && standardMessage->GetType() == 0xc53d10aa)
	{
		uint32_t group = standardMessage->GetData1();
		uint32_t instance = standardMessage->GetData2();
		if (group == 0xe7e2c2db && instance == 0x68f5524a)
			ReadSimulatorTunableValues();
	}
	return true;
}
#pragma code_seg()
