// cSC4Pedestrian_00546A10::HandleEnterState: sets the flags of the new state (8 leads a riot, 9 follows one).
typedef unsigned int uint32_t;
struct tAutomataState_00546A10 { int field_0x00; int type; };
// a value that runs since its last change of rate; same member as in the matched 0x00546530
struct cTimedValue_00546A10
{
	float value, rate, field_0x08, field_0x0c;
	void Set(float newRate, float newField_0x08);   // 0x004FDF90
};
class cSC4TrafficAutomaton_00546A10
{
public:
	virtual void vfn_0x00_00546A10(); virtual void vfn_0x04_00546A10(); virtual void vfn_0x08_00546A10(); virtual void vfn_0x0c_00546A10(); virtual void vfn_0x10_00546A10(); virtual void vfn_0x14_00546A10(); virtual void vfn_0x18_00546A10(); virtual void vfn_0x1c_00546A10(); virtual void vfn_0x20_00546A10(); virtual void vfn_0x24_00546A10(); virtual void vfn_0x28_00546A10(); virtual void vfn_0x2c_00546A10(); virtual void vfn_0x30_00546A10(); virtual void vfn_0x34_00546A10(); virtual void vfn_0x38_00546A10(); virtual void vfn_0x3c_00546A10(); virtual void vfn_0x40_00546A10(); virtual void vfn_0x44_00546A10(); virtual void vfn_0x48_00546A10(); virtual void vfn_0x4c_00546A10(); virtual void vfn_0x50_00546A10(); virtual void vfn_0x54_00546A10(); virtual void vfn_0x58_00546A10(); virtual void vfn_0x5c_00546A10(); virtual void vfn_0x60_00546A10(); virtual void vfn_0x64_00546A10(); virtual void vfn_0x68_00546A10(); virtual void vfn_0x6c_00546A10(); virtual void vfn_0x70_00546A10(); virtual void vfn_0x74_00546A10();
	virtual void SetAutomataFlag_00546A10(uint32_t flag, bool on);      // +0x78
	virtual void vfn_0x7c_00546A10(); virtual void vfn_0x80_00546A10(); virtual void vfn_0x84_00546A10(); virtual void vfn_0x88_00546A10(); virtual void vfn_0x8c_00546A10(); virtual void vfn_0x90_00546A10(); virtual void vfn_0x94_00546A10(); virtual void vfn_0x98_00546A10(); virtual void vfn_0x9c_00546A10(); virtual void vfn_0xa0_00546A10(); virtual void vfn_0xa4_00546A10(); virtual void vfn_0xa8_00546A10(); virtual void vfn_0xac_00546A10(); virtual void vfn_0xb0_00546A10(); virtual void vfn_0xb4_00546A10(); virtual void vfn_0xb8_00546A10(); virtual void vfn_0xbc_00546A10(); virtual void vfn_0xc0_00546A10(); virtual void vfn_0xc4_00546A10(); virtual void vfn_0xc8_00546A10(); virtual void vfn_0xcc_00546A10(); virtual void vfn_0xd0_00546A10(); virtual void vfn_0xd4_00546A10(); virtual void vfn_0xd8_00546A10(); virtual void vfn_0xdc_00546A10(); virtual void vfn_0xe0_00546A10(); virtual void vfn_0xe4_00546A10(); virtual void vfn_0xe8_00546A10(); virtual void vfn_0xec_00546A10(); virtual void vfn_0xf0_00546A10(); virtual void vfn_0xf4_00546A10(); virtual void vfn_0xf8_00546A10(); virtual void vfn_0xfc_00546A10(); virtual void vfn_0x100_00546A10(); virtual void vfn_0x104_00546A10(); virtual void vfn_0x108_00546A10(); virtual void vfn_0x10c_00546A10(); virtual void vfn_0x110_00546A10(); virtual void vfn_0x114_00546A10(); virtual void vfn_0x118_00546A10(); virtual void vfn_0x11c_00546A10(); virtual void vfn_0x120_00546A10(); virtual void vfn_0x124_00546A10(); virtual void vfn_0x128_00546A10(); virtual void vfn_0x12c_00546A10(); virtual void vfn_0x130_00546A10(); virtual void vfn_0x134_00546A10(); virtual void vfn_0x138_00546A10(); virtual void vfn_0x13c_00546A10(); virtual void vfn_0x140_00546A10(); virtual void vfn_0x144_00546A10(); virtual void vfn_0x148_00546A10(); virtual void vfn_0x14c_00546A10(); virtual void vfn_0x150_00546A10(); virtual void vfn_0x154_00546A10(); virtual void vfn_0x158_00546A10(); virtual void vfn_0x15c_00546A10(); virtual void vfn_0x160_00546A10(); virtual void vfn_0x164_00546A10(); virtual void vfn_0x168_00546A10(); virtual void vfn_0x16c_00546A10(); virtual void vfn_0x170_00546A10(); virtual void vfn_0x174_00546A10(); virtual void vfn_0x178_00546A10(); virtual void vfn_0x17c_00546A10(); virtual void vfn_0x180_00546A10(); virtual void vfn_0x184_00546A10(); virtual void vfn_0x188_00546A10(); virtual void vfn_0x18c_00546A10(); virtual void vfn_0x190_00546A10(); virtual void vfn_0x194_00546A10(); virtual void vfn_0x198_00546A10(); virtual void vfn_0x19c_00546A10(); virtual void vfn_0x1a0_00546A10(); virtual void vfn_0x1a4_00546A10(); virtual void vfn_0x1a8_00546A10(); virtual void vfn_0x1ac_00546A10(); virtual void vfn_0x1b0_00546A10(); virtual void vfn_0x1b4_00546A10(); virtual void vfn_0x1b8_00546A10(); virtual void vfn_0x1bc_00546A10(); virtual void vfn_0x1c0_00546A10(); virtual void vfn_0x1c4_00546A10(); virtual void vfn_0x1c8_00546A10(); virtual void vfn_0x1cc_00546A10(); virtual void vfn_0x1d0_00546A10(); virtual void vfn_0x1d4_00546A10(); virtual void vfn_0x1d8_00546A10(); virtual void vfn_0x1dc_00546A10(); virtual void vfn_0x1e0_00546A10(); virtual void vfn_0x1e4_00546A10(); virtual void vfn_0x1e8_00546A10(); virtual void vfn_0x1ec_00546A10(); virtual void vfn_0x1f0_00546A10(); virtual void vfn_0x1f4_00546A10(); virtual void vfn_0x1f8_00546A10(); virtual void vfn_0x1fc_00546A10(); virtual void vfn_0x200_00546A10(); virtual void vfn_0x204_00546A10(); virtual void vfn_0x208_00546A10(); virtual void vfn_0x20c_00546A10(); virtual void vfn_0x210_00546A10(); virtual void vfn_0x214_00546A10();
	virtual void SnapToPath_00546A10();                                  // +0x218
	bool HandleEnterState(tAutomataState_00546A10 *state);              // 0x005546E0
};
class cSC4Pedestrian_00546A10 : public cSC4TrafficAutomaton_00546A10
{
public:
	char pad_0x04[0x19c];                                      // TODO(layout)
	cTimedValue_00546A10 animation;                                // +0x1a0
	bool DoRiotLeaderTick_00546A10(float dt, bool start);               // 0x00546220
	bool HandleEnterState(tAutomataState_00546A10 *state);
};
#pragma code_seg(".text$00546A10")
bool cSC4Pedestrian_00546A10::HandleEnterState(tAutomataState_00546A10 *state)
{
	if (cSC4TrafficAutomaton_00546A10::HandleEnterState(state))
		return true;
	if (state)
	{
		// Case 4 falls through into cases 2 and 3. Case 9 keeps a body of its own: the binary shares its tail (0x546b34) with
		// case 4 because cl merges them, but the five forms tried in which case 9 falls through into case 4 all differ.
		// The place of cases 4, 2 and 3 is not certain: before or behind case 7 gives the same bytes.
		switch (state->type)
		{
		case 1:
			SetAutomataFlag_00546A10(0x2000, true);
			SetAutomataFlag_00546A10(0x4000, true);
			SetAutomataFlag_00546A10(0x20000, true);
			break;
		case 6:
			SetAutomataFlag_00546A10(2, true);
			SetAutomataFlag_00546A10(0x2000, false);
			SnapToPath_00546A10();
			break;
		case 4:
			SetAutomataFlag_00546A10(2, true);
			// falls through
		case 2:
		case 3:
			SetAutomataFlag_00546A10(0x2000, true);
			SetAutomataFlag_00546A10(0x4000, false);
			break;
		case 7:
			break;
		case 8:
			animation.Set(1.0f / 720.0f, 0.0f);
			SetAutomataFlag_00546A10(2, true);
			SetAutomataFlag_00546A10(0x2000, true);
			SetAutomataFlag_00546A10(0x4000, false);
			SetAutomataFlag_00546A10(0x10000, true);
			SetAutomataFlag_00546A10(0x1000000, true);
			SetAutomataFlag_00546A10(0x2000000, true);
			SetAutomataFlag_00546A10(0x10000000, true);
			DoRiotLeaderTick_00546A10(0.0f, true);
			break;
		case 9:
			animation.Set(1.0f / 720.0f, 0.0f);
			SetAutomataFlag_00546A10(2, true);
			SetAutomataFlag_00546A10(0x2000, true);
			SetAutomataFlag_00546A10(0x4000, false);
			break;
		default:
			SetAutomataFlag_00546A10(0x4000, false);
			SetAutomataFlag_00546A10(0x2000, false);
			SnapToPath_00546A10();
			break;
		}
	}
	else
	{
		SetAutomataFlag_00546A10(0x2000, false);
		SetAutomataFlag_00546A10(0x4000, false);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
