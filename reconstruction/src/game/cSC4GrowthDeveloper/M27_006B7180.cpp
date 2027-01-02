typedef unsigned int uint;
typedef long long longlong;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned int __fastcall FUN_006b7030(int arg1, int _edx, int *arg2);
void __fastcall FUN_006b7180(int *arg1);
unsigned int __fastcall FUN_006b71c0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int  FUN_006b8960();
unsigned int __fastcall FUN_006b8970(int *arg1, int _edx, uint arg2, int *arg3);
void __fastcall FUN_006b89f0(int arg1);
unsigned int  DoMessage_006B8AA0(int *arg1);
unsigned int  FUN_006b8b10();
unsigned int __fastcall FUN_006b8b20(int *arg1, int _edx, uint arg2, int *arg3);
void  ReadTuningParams_006B8C70();
void __fastcall FUN_006b8d50(int *arg1, int _edx, float *arg2);
void  FUN_006b8f10();
/* WARNING: Type propagation algorithm not settling */ void __fastcall FUN_006b8f20(int arg1);
int __fastcall FUN_006b9400(int arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_006b9820(int arg1, int _edx, uint *arg2, uint *arg3);
unsigned int  GetSimulatorType_006B9840();
unsigned long long __fastcall FUN_006b9850(int arg1);
unsigned int __fastcall FUN_006b9880(int arg1, int _edx, int *arg2);
int __fastcall Release(int *arg1);
void __fastcall FUN_006ba120(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
int  FUN_006ba220(int arg1, int arg2, int arg3);
int __fastcall FUN_006ba3a0(int arg1);
void __fastcall FUN_006ba5c0(int arg1, int _edx, int arg2, int arg3);
int __fastcall FUN_006ba810(int arg1);
int __fastcall FUN_006ba840(int arg1, int _edx, int arg2);
longlong __fastcall FUN_006baa70(int arg1);
unsigned int __fastcall FUN_006bab30(int arg1);
unsigned int __fastcall GetFirstRoadTileNeighbor(int arg1, int _edx, int *arg2);
unsigned char __fastcall FUN_006bae30(int arg1);
void __fastcall FUN_006baee0(int *arg1, int _edx, int arg2);
void __fastcall FUN_006bb830(int arg1);
int __fastcall FUN_006bb8c0(int *arg1);
void __fastcall FUN_006bcaa0(int arg1, int _edx, int arg2, int arg3, char arg4, char arg5);
void RZSTLFree(void *block);
extern unsigned char DAT_00b0d2a4;
extern unsigned char DAT_00b0d2a8;
extern unsigned char DAT_00b0d2ac;
extern unsigned char DAT_00b0d2b0;
extern unsigned char DAT_00b0d2b4;
extern unsigned char DAT_00b0d2b8;
extern unsigned char DAT_00b0d2bc;
extern unsigned char DAT_00b0d2c0;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d14;
extern unsigned char DAT_00b43d5c;
extern unsigned char DAT_00b43d68;
extern unsigned char DAT_00b43d9c;
extern unsigned char DAT_00b43dc4;
extern unsigned char DAT_00b490a4;
extern unsigned char DAT_00b490a8;
extern unsigned char DAT_00b490b0;
extern unsigned char PTR_FUN_00a86364;
extern unsigned char PTR_FUN_00ab145c;
extern unsigned char PTR_FUN_00ab1474;
extern unsigned char PTR_FUN_00ab1488;
extern unsigned char PTR_FUN_00ab1508;
extern unsigned char PTR_FUN_00ab1520;
extern unsigned char PTR_FUN_00ab1530;
extern unsigned char PTR_FUN_00ab1554;
extern unsigned char PTR_FUN_00ab156c;
extern unsigned char PTR_FUN_00ab157c;
extern unsigned char PTR_FUN_00ab15dc;
extern unsigned char PTR_FUN_00ab1610;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;

unsigned int __fastcall FUN_006b7030(int arg1, int _edx, int *arg2);
unsigned int __fastcall FUN_006b71c0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int __fastcall FUN_006b8970(int *arg1, int _edx, uint arg2, int *arg3);
void __fastcall FUN_006b89f0(int arg1);
unsigned int  DoMessage_006B8AA0(int *arg1);
unsigned int __fastcall FUN_006b8b20(int *arg1, int _edx, uint arg2, int *arg3);
void  ReadTuningParams_006B8C70();
void __fastcall FUN_006b8d50(int *arg1, int _edx, float *arg2);
void  FUN_006b8f10();
/* WARNING: Type propagation algorithm not settling */ void __fastcall FUN_006b8f20(int arg1);
int __fastcall FUN_006b9400(int arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_006b9820(int arg1, int _edx, uint *arg2, uint *arg3);
unsigned int __fastcall FUN_006b9880(int arg1, int _edx, int *arg2);
int __fastcall Release(int *arg1);
void __fastcall FUN_006ba120(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
int  FUN_006ba220(int arg1, int arg2, int arg3);
void __fastcall FUN_006ba5c0(int arg1, int _edx, int arg2, int arg3);
int __fastcall FUN_006ba840(int arg1, int _edx, int arg2);
longlong __fastcall FUN_006baa70(int arg1);
unsigned int __fastcall FUN_006bab30(int arg1);
unsigned int __fastcall GetFirstRoadTileNeighbor(int arg1, int _edx, int *arg2);
unsigned char __fastcall FUN_006bae30(int arg1);
void __fastcall FUN_006baee0(int *arg1, int _edx, int arg2);
void __fastcall FUN_006bb830(int arg1);
int __fastcall FUN_006bb8c0(int *arg1);
void __fastcall FUN_006bcaa0(int arg1, int _edx, int arg2, int arg3, char arg4, char arg5);

#pragma code_seg(".text$006B7180")
void __fastcall FUN_006b7180(int *arg1)
{
  int *pi1;
  int *pi2;
  
  pi1 = (int *)arg1[1];
  for (pi2 = (int *)*arg1; pi2 != pi1; pi2 = pi2 + 4) {
    if (*pi2 != 0) {
      RZSTLFree((void *)*pi2);
    }
  }
  if (*arg1 != 0) {
    RZSTLFree((void *)*arg1);
  }
  return;
}

class cSC4GrowthDeveloper_006B7530
{
public:
  bool GrowthAndDeclineListsAreValid();
  void *GetDeclineList();
  unsigned char GetPowerSupplyCap();
  unsigned char GetWaterSupplyCap();
  unsigned char GetFireCoverageCap();
  unsigned char GetParkCap();
  void *GetStylePercentages();
  uint GetDesirabilityThreshold();
  void StartMapUpdate();
  bool IsMapUpdateFinished();

  char unknown_0x00[0x94];
  uint desirabilityThreshold;
  char unknown_0x98[0x14];
  unsigned char powerSupplyCap;
  unsigned char waterSupplyCap;
  unsigned char fireCoverageCap;
  unsigned char parkCap;
  char unknown_0xb0[0x10];
  uint stylePercentages;
  char unknown_0xc4[0x10];
  int mapUpdateState;
  char unknown_0xd8[0x20];
  uint declineList;
};

#pragma code_seg(".text$006B7530")
bool cSC4GrowthDeveloper_006B7530::GrowthAndDeclineListsAreValid()
{
  return mapUpdateState < 0x11;
}

#pragma code_seg(".text$006B7540")
void *cSC4GrowthDeveloper_006B7530::GetDeclineList()
{
  return &declineList;
}

#pragma code_seg(".text$006B7550")
unsigned char cSC4GrowthDeveloper_006B7530::GetPowerSupplyCap()
{
  return powerSupplyCap;
}

#pragma code_seg(".text$006B7560")
unsigned char cSC4GrowthDeveloper_006B7530::GetWaterSupplyCap()
{
  return waterSupplyCap;
}

#pragma code_seg(".text$006B7570")
unsigned char cSC4GrowthDeveloper_006B7530::GetFireCoverageCap()
{
  return fireCoverageCap;
}

#pragma code_seg(".text$006B7580")
unsigned char cSC4GrowthDeveloper_006B7530::GetParkCap()
{
  return parkCap;
}

#pragma code_seg(".text$006B7590")
void *cSC4GrowthDeveloper_006B7530::GetStylePercentages()
{
  return &stylePercentages;
}

#pragma code_seg(".text$006B75A0")
uint cSC4GrowthDeveloper_006B7530::GetDesirabilityThreshold()
{
  return desirabilityThreshold;
}

#pragma code_seg(".text$006B75B0")
void cSC4GrowthDeveloper_006B7530::StartMapUpdate()
{
  if (mapUpdateState == 0) {
    mapUpdateState = 1;
  }
}

#pragma code_seg(".text$006B75D0")
bool cSC4GrowthDeveloper_006B7530::IsMapUpdateFinished()
{
  return mapUpdateState == 0;
}

#pragma code_seg(".text$006B8960")
unsigned int  FUN_006b8960()
{
  return 0xa990c022;
}

class cSC4IndustrialSimulator_006B8A10
{
public:
  bool Shutdown();

  char unknown_0x00[0xc];
  bool initialized;
};

#pragma code_seg(".text$006B8A10")
bool cSC4IndustrialSimulator_006B8A10::Shutdown()
{
  if (initialized) {
    initialized = false;
  }
  return true;
}

#pragma code_seg(".text$006B8B10")
unsigned int  FUN_006b8b10()
{
  return 0xea09d4ae;
}

#pragma code_seg(".text$006B9840")
unsigned int  GetSimulatorType_006B9840()
{
  return 0x2a398ed6;
}

#pragma code_seg(".text$006B9850")
unsigned long long __fastcall FUN_006b9850(int arg1)
{
  return *(unsigned long long *)(arg1 + 0x38);
}

#pragma code_seg(".text$006BA3A0")
int __fastcall FUN_006ba3a0(int arg1)
{
  int i1;
  char *pc2;
  int i3;
  
  i3 = *(int *)(arg1 + 0x10);
  i1 = 0;
  if (0 < i3) {
    pc2 = (char *)(*(int *)(arg1 + 0x1c) + 0xc);
    do {
      if (*pc2 != '\0') {
        i1 = i1 + 1;
      }
      pc2 = pc2 + 0x20;
      i3 = i3 + -1;
    } while (i3 != 0);
  }
  return i1;
}


#pragma code_seg(".text$006BA810")
int __fastcall FUN_006ba810(int arg1)
{
  int i1;
  int i2;
  
  i1 = 0;
  for (i2 = *(int *)(arg1 + 0x1c); i2 != *(int *)(arg1 + 0x20); i2 = i2 + 0x20) {
    i1 = i1 + (*(int *)(i2 + 0x14) - *(int *)(i2 + 0x18));
  }
  return i1;
}
#pragma code_seg()

#include <vector>
#include <algorithm>
// Class and member names are inferred.
struct cGrowthShare_006BA7B0
{
	char pad_0x00[0xc];
	bool active;                  // 0x0c
	char pad_0x0d[7];
	int capacity;                 // 0x14
	int used;                     // 0x18
	char pad_0x1c[4];
};
class cSC4GrowthDeveloper_006BA7B0
{
public:
	void GetTotals(int *available, int *used, int *capacity);
	void DistributeUsed();

	char pad_0x00[0x10];
	int shareCount;                     // 0x10
	char pad_0x14[8];
	std::vector<cGrowthShare_006BA7B0> shares;   // 0x1c
};
#pragma code_seg(".text$006BA7B0")
void cSC4GrowthDeveloper_006BA7B0::GetTotals(int *available, int *used, int *capacity)
{
	*used = 0;
	*capacity = 0;
	*available = 0;
	for (std::vector<cGrowthShare_006BA7B0>::iterator it = shares.begin(); it != shares.end(); ++it)
	{
		*available += it->capacity - it->used;
		*capacity += it->capacity;
		*used += it->used;
	}
}
#pragma code_seg(".text$006BABC0")
void cSC4GrowthDeveloper_006BA7B0::DistributeUsed()
{
	int used, capacity, available;
	GetTotals(&available, &used, &capacity);
	if (used > 0)
	{
		int activeCount = 0;
		for (int i = 0; i < shareCount; i++)
		{
			if (shares[i].active)
				activeCount++;
		}
		if (activeCount > 0)
		{
			int share = capacity / activeCount;
			for (std::vector<cGrowthShare_006BA7B0>::iterator it = shares.begin(); it != shares.end(); ++it)
			{
				if (it->active)
				{
					int amount = std::min(used, share);
					used -= amount;
					it->used = amount;
				}
			}
		}
	}
}
#pragma code_seg()
