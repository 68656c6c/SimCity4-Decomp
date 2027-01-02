#include "cIGZCommandParameterSet.h"
#include "cIGZMessage2Standard.h"
#include "cIGZVariant.h"
#include "cISC4Occupant.h"
#include "cISCPropertyHolder.h"
#include "cISTETerrain.h"
#include "cRZCmdLine.h"
#include "cRZString.h"
#include "cS3DVector3.h"
#include "cSC4FloraSimulator.h"
#include "SC4MessageIDs.h"
#include "SC4Rect.h"

extern "C" uint32_t RZConvertToUint32A(const char *text);   // 0x0090FE93

#pragma code_seg(".text$006B2F70")
bool cSC4FloraSimulator::DoMessage(cIGZMessage2 *message2)
{
	cIGZMessage2Standard *message = static_cast<cIGZMessage2Standard *>(message2);
	switch (message->GetType())
	{
	case kSC4MessageCityEstablished:
		isSimulationEnabled = false;
		if (!isPropagationEnabled)
			break;
	case kSC4MessageCityObliterated:
		isSimulationEnabled = true;
		break;
	case 0x230e27ac:
		if (message->GetData1() == 0x95bdc9c)
		{
			cRZCmdLine command(static_cast<cIGZString *>(message->GetVoid2())->ToChar());
			if (command.argc() >= 2)
			{
				cRZString action(command[1]);
				action.MakeLower();
				if (action == "on")
				{
					if (isFloraEnabled != true)
						isFloraEnabled = true;
				}
				else if (action == "off")
					EnableFlora(false);
				else if (action == "preserve")
				{
					isFloraPreserved = true;
					if (command.argc() >= 3)
					{
						cRZString option(command[2]);
						option.MakeLower();
						if (option == "off")
							isFloraPreserved = false;
					}
				}
				else if (action == "propogation")
				{
					isPropagationEnabled = true;
					isSimulationEnabled = true;
					if (command.argc() >= 3)
					{
						cRZString option(command[2]);
						option.MakeLower();
						if (option == "off")
						{
							isPropagationEnabled = false;
							isSimulationEnabled = false;
						}
					}
				}
				else if (action == "blast")
				{
					uint32_t blastCount = RZConvertToUint32A(command[2].c_str());
					uint32_t seedCount = RZConvertToUint32A(command[3].c_str());
					uint32_t radius = RZConvertToUint32A(command[4].c_str());
					for (uint32_t i = 0; i < blastCount; ++i)
					{
						float centerX = random.RandomDoubleUniform() * citySizeX;
						float centerZ = random.RandomDoubleUniform() * citySizeZ;
						for (uint32_t j = 0; j < seedCount; ++j)
						{
							float x = (float)(random.RandomDoubleGaussian() * radius + centerX);
							float z = (float)(random.RandomDoubleGaussian() * radius + centerZ);
							if (x >= 0.0 && z >= 0.0 && x < citySizeX && z <= citySizeZ)
							{
								float score;   // not used
								DropSeed(GetBestFloraTypeForLocation(x, z, score), x, z);
							}
						}
					}
				}
				return true;
			}
		}
	case 0xc53d10aa:
	{
		message->GetData1();
		uint32_t instance = message->GetData2();
		if (GetStaticFloraData(instance))
		{
			mFloraTypeArray.clear();
			mFloraDataMap.clear();
			reinterpret_cast<std::map<int, int> &>(mFloraFamilyMap).clear();   // 0x00510C40; the real one also frees the vectors
			LoadAllStandardFloraTypes();
		}
		if (instance == 0x1a2fdb6a)
			ReadSimulatorTunableValues();
		break;
	}
	case kSC4MessageSimNewDay:
		DoDailySimulation();
		break;
	case kSC4MessageTerrainHeightsChanged:
		if (terrain && terrain->IsInitialized())
		{
			uint32_t cornerX = message->GetData1();
			uint32_t cornerZ = message->GetData2();
			SC4Rect<int32_t> cells;
			cells.left = (int)(cornerX >> 16) - 1;
			cells.top = (int)(cornerZ >> 16) - 1;
			cells.right = (unsigned short)cornerX;
			cells.bottom = (unsigned short)cornerZ;
			if (cells.left < 0)
				cells.left = 0;
			if (cells.right >= cellCountX)
				cells.right = cellCountX - 1;
			if (cells.top < 0)
				cells.top = 0;
			if (cells.bottom >= cellCountZ)
				cells.bottom = cellCountZ - 1;
			DoTerrainAltitudeChange(cells);
		}
		break;
	case kSC4MessageSimNewMonth:
		currentDate = message->GetData1();
		DoMonthlySimulation();
		break;
	case kSC4MessageRemoveOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		if (!occupant->AsPropertyHolder()->HasProperty(0x29244db))
			DoOccupantRemoved(occupant, message->GetData3());
		break;
	}
	case kSC4MessageInsertOccupant:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		if (!occupant->AsPropertyHolder()->HasProperty(0x29244db))
			DoOccupantInserted(occupant, message->GetData3());
		break;
	}
	case 0xab99a64b:
	{
		cIGZCommandParameterSet *parameters = static_cast<cIGZCommandParameterSet *>(message->GetVoid1());
		uint32_t type = (*parameters)[0]->GetValUint32();
		cS3DVector3 position;
		position.x = (*parameters)[1]->GetValFloat32();
		position.y = (*parameters)[2]->GetValFloat32();
		position.z = -1.0f;
		AddNewFloraOccupant(type, &position.x, false);
		break;
	}
	}
	return true;
}
#pragma code_seg()
