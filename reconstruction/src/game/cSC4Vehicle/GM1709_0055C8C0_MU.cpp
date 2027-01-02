#include "cSC4Vehicle.h"
#include "SC4MessageIDs.h"
#pragma intrinsic(sqrt)
extern const float DAT_00b0a0e8_0055C8C0;
inline void Normalize(cS3DVector3 &v) { float inv = DAT_00b0a0e8_0055C8C0 / v.Length(); v.x *= inv; v.y *= inv; v.z *= inv; }
struct G234Q_0055C8C0_0055C8C0 { char b[22]; void Ctor_00913A5C(int a); };   // a random number generator, the constructor with a seed
cS3DVector3 __cdecl G234_F_0080B730_0055C8C0(G234Q_0055C8C0_0055C8C0* in);
void __cdecl G234_F_005F98C0_0055C8C0(unsigned id, int a, int b, int c, int d, int e);   // SC4PostMessage2() of the Mac build

#pragma code_seg(".text$0055C8C0")
bool cSC4Vehicle::HandleCollision(cISC4Automaton *other, const cS3DVector3 &)
{
	if (!other)
		return true;
	G234_F_005F98C0_0055C8C0(kSC4MessageAutomataCollision, 0, 0, 0, 0, 0);
	// GetBehavior() gives the number of the state (0x00509920), its declared result type is wrong
	if (reinterpret_cast<uint32_t>(GetBehavior()) != 0x14)
	{
		G234Q_0055C8C0_0055C8C0 random;
		random.Ctor_00913A5C(-1);
		direction += G234_F_0080B730_0055C8C0(&random) * 0.5f;
		Normalize(direction);
		SetAutomataFlag(0x10000000, true);
		if (!PushState(0x14, 0, 5000.0f, true, 0, 0, 0))
			return false;
	}
	return true;
}
#pragma code_seg()
