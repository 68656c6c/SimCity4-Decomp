// cSC4TrafficSimulator::GetTravelTimeRatio(long x, long z, TravelType) const: the travel time factor of a cell for a travel type.
// 1.0 unless congestion affects the travel type and the cell has its network; then the load of all enabled travel types, both ways,
// against the capacity of the network.
struct cEdgeDensity_007103B0
{
	char pad_0x00[0x20];
	unsigned short density;                             // +0x20
	unsigned int GetDensity() const { return density; }
};
struct cCellNetwork_007103B0                                     // one network of a cell
{
	float invCapacity;                                  // +0x00
	unsigned short field_0x04;
	unsigned char networkType;                           // +0x06
	char pad_0x07[0x14 - 7];
	cCellNetwork_007103B0 *next;                                 // +0x14
};
struct cCellNetworkRow_007103B0
{
	cCellNetwork_007103B0 **begin, **end, **capacity;
};
class cSC4ResponseCurve_007103B0
{
public:
	float GetOutputValue(float input);                  // 0x5F4250
};
extern cSC4ResponseCurve_007103B0 gTravelTimeCurve_007103B0;              // 0xB4B2F0
extern bool gTravelTypeAffected_007103B0[];                      // 0xB4B100
extern const int kNetworkOfTravelType_007103B0[9];                   // 0xAB31A8

class cSC4TrafficSimulator_007103B0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual const cEdgeDensity_007103B0 &GetTrafficEdgeDensity(int x, int z, int travelType, bool returnTrip) const;     // +0x30
	float GetTravelTimeRatio(int x, int z, int travelType) const;
private:
	cCellNetwork_007103B0 *GetNetworkInfo(int networkType, int x, int z) const                                       // 0x70FB30
	{
		for (cCellNetwork_007103B0 *network = networks[x].begin[z]; network; network = network->next)
			if (network->networkType == networkType)
				return network;
		return 0;
	}
	char pad_0x04[0x7c - 4];
	cCellNetworkRow_007103B0 *networks;                          // +0x7c
	char pad_0x80[0xc34 - 0x80];
	bool travelTypeEnabled[9];                               // +0xc34
};
#pragma code_seg(".text$007103B0")
float cSC4TrafficSimulator_007103B0::GetTravelTimeRatio(int x, int z, int travelType) const
{
	float ratio = 1.0f;
	if (gTravelTypeAffected_007103B0[travelType])
	{
		unsigned int load = 0;
		for (int i = 0; i < 9; ++i)
		{
			if (travelTypeEnabled[i])
			{
				load += GetTrafficEdgeDensity(x, z, i, false).GetDensity();
				load += GetTrafficEdgeDensity(x, z, i, true).GetDensity();
			}
		}
		int networkType = kNetworkOfTravelType_007103B0[travelType];
		cCellNetwork_007103B0 *network = GetNetworkInfo(networkType, x, z);
		if (network)
		{
			float usage = load * network->invCapacity;
			ratio = gTravelTimeCurve_007103B0.GetOutputValue(usage);
		}
	}
	return ratio;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
