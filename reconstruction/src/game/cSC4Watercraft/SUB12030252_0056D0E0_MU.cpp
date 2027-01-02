#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4VisualEffect.h"
#include "cSC4Watercraft.h"

class cSC4WatercraftManager
{
public:
	void DoneDocking(cISC4Lot *station, cSC4Watercraft *boat);   // 0x0056CFE0
	void DoneQueueing(cISC4Lot *station, cSC4Watercraft *boat);   // 0x0056D060
};
extern cISC4City *g_B43CEC_0056D0E0;
extern cIGZMessageServer2 *g_B43CCC_0056D0E0;

#pragma code_seg(".text$0056D0E0")
bool cSC4Watercraft::Shutdown()
{
	if (IsInitialized()) {
		if (towedBoat) {
			towedBoat->PushState(kStateFadeOut, 0, -1.0f, false, 0, 0, 0);
			towedBoat.AsPPVoid();   // releases it
		}
		towingBoat.AsPPVoid();
		cSC4WatercraftManager *manager = reinterpret_cast<cSC4WatercraftManager *>(g_B43CEC_0056D0E0->GetWatercraftManager());
		if (manager) {
			if (stations[0].active) {
				manager->DoneQueueing(stations[0].station, this);
				manager->DoneDocking(stations[0].station, this);
			}
			if (stations[1].active) {
				manager->DoneQueueing(stations[1].station, this);
				manager->DoneDocking(stations[1].station, this);
			}
		}
		if (g_B43CCC_0056D0E0)
			g_B43CCC_0056D0E0->RemoveNotification(this, 0xac400a31);
		stations[0].active = false;
		stations[0].station.AsPPVoid();
		stations[1].active = false;
		stations[1].station.AsPPVoid();
		currentRoute.active = false;
		currentRoute.station.AsPPVoid();
		nbrPier.AsPPVoid();
		if (cloudEffect) {
			cloudEffect->Stop(1);
			cloudEffect.AsPPVoid();
		}
		if (groundingEffect) {
			groundingEffect->Stop(1);
			groundingEffect.AsPPVoid();
		}
		if (splashEffect) {
			splashEffect->Stop(1);
			splashEffect.AsPPVoid();
		}
		if (ropeThrowEffect) {
			ropeThrowEffect->Stop(1);
			ropeThrowEffect.AsPPVoid();
		}
		if (ropeEffect) {
			ropeEffect->Stop(1);
			ropeEffect.AsPPVoid();
		}
		if (waterskiEffect) {
			waterskiEffect->Stop(1);
			waterskiEffect.AsPPVoid();
		}
	}
	return cSC4Automaton::Shutdown();
}
#pragma code_seg()
