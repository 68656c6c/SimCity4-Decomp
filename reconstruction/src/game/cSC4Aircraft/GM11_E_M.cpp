#include "cSC4Aircraft.h"
#include "SC4MessageIDs.h"

struct G11Out { void Copy(const void*); };
struct G11E1 { char p[0x44]; int loc; void GetCityLocations(G11Out* o); };
struct G11Nd { G11Nd* a; G11Nd* b; };
struct G11E2 { G11Nd* head; G11Nd* Alloc(int, int); G11E2* ctor(); };
struct G11E4 { unsigned v; bool HasConnectionOnEdge(unsigned e); };
struct G11E5 { void A(); void B(unsigned); void SendAdvisorUpgradeMessage(int); };
extern bool G11gflag;
unsigned __cdecl G11bs(unsigned, unsigned, unsigned);
struct G11E6 { int p; unsigned v; unsigned set(unsigned a, unsigned b); };
struct G11E7b { bool Close(int, int); };
struct G11E7c { void N(void*); };
struct G11E7 : G11E7b { char p[0x1e8 - 1]; G11E7c* c; bool Close(int, int); };
struct G11E8 { virtual void v0(); virtual void AddRef(); bool QueryInterface(unsigned iid, void** out); };
#pragma code_seg(".text$004A4C20")
void G11E1::GetCityLocations(G11Out* o) { o->Copy(&loc); }
#pragma code_seg(".text$00421A90")
G11E2* G11E2::ctor() { head = 0; G11Nd* n = Alloc(1, 0); n->a = n; n->b = n; head = n; return this; }
#pragma code_seg(".text$004FA830")
bool cSC4Aircraft::HandleExitState(const tAutomataState *state)
{
	if (state && state->stateType == 0x10)
		isPlayerDriven = false;
	return cSC4Automaton::HandleExitState(state);
}
#pragma code_seg(".text$00620EC0")
bool G11E4::HasConnectionOnEdge(unsigned e) { return ((v >> (e * 8)) & 3) != 0; }
#pragma code_seg(".text$00700F20")
void G11E5::SendAdvisorUpgradeMessage(int) { if (G11gflag) { A(); return; } B(kSC4MessageGrowSeaport); }
#pragma code_seg(".text$00464180")
unsigned G11E6::set(unsigned a, unsigned b) { unsigned x = v; v = G11bs(b, x, a); return a; }
#pragma code_seg(".text$0049A430")
bool G11E7::Close(int a, int b) { bool r = G11E7b::Close(a, b); if (r) c->N(this); return r; }
#pragma code_seg(".text$00683270")
bool G11E8::QueryInterface(unsigned iid, void** out) { *out = 0; if (iid == 1 || iid == 0xa787d86b) { *out = this; if (this) { AddRef(); return true; } } return false; }
#pragma code_seg()
