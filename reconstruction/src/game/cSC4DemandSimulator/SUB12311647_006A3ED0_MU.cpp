// cSC4DemandSimulator::EvaluateConnectionUtilization (0x006A3ED0). The names of the data members are ours.
#include <new>
#include <list>
#include <map>
#include <set>
#include <vector>
#include <math.h>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cRZAutoRefCount.h"
#include "cISC4City.h"
#include "cISC4Demand.h"
#include "cISC4NeighborConnection.h"
#include "cISC4RegionalCity.h"
#include "cISC4SeaportDeveloper.h"
#include "cISC4TrafficSimulator.h"
#include "gzcom.h"

class tConnectionList : public std::list<cRZAutoRefCount<cISC4NeighborConnection>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4NeighborConnection> > > {};
class tCityList : public std::list<cRZAutoRefCount<cISC4RegionalCity>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4RegionalCity> > > {};

class cISC4NeighborsSimulator : public cIGZUnknown
{
public:
	virtual void vfn_0x0C(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C(); virtual void vfn_0x20();
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3C();
	virtual void GetAllConnections(tConnectionList &connections);   // +0x40
	virtual void GetConnectionsOfType(int network, tConnectionList &connections);   // +0x44
	virtual void vfn_0x48(); virtual void vfn_0x4C();
	virtual void GetAdjacentCities(tCityList &cities, int scope);   // +0x50
	virtual void GetConnectedCities(tCityList &cities, int scope);   // +0x54
};
extern cISC4TrafficSimulator *gTrafficSimulator;   // 0x00B43DA8

class cISC4AirportDeveloper : public cIGZUnknown
{
public:
	virtual void vfn_0x0C(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1C(); virtual void vfn_0x20();
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2C(); virtual void vfn_0x30();
	virtual uint32_t GetNumAirportTrips();   // +0x34
};
// The members are named after their use here: demand 0x3800 receives the first total,
// demands 0x4800 and 0x4900 the second.
inline bool Contains(const std::set<cISC4RegionalCity *> &cities, cISC4RegionalCity *city) { return cities.find(city) != cities.end(); }
class cSC4DemandSimulator
{
public:
	void EvaluateConnectionUtilization();

private:
	char pad_0x00[0x34];
	cISC4City *mCity;   // +0x34
	char pad_0x38[0x0c];
	cISC4NeighborsSimulator *mNeighborsSimulator;   // +0x44
	char pad_0x48[8];
	std::map<unsigned long, cISC4Demand *> mDemands;   // +0x50
	char pad_0x5c[0x4c];
	float mCommercialCap;   // +0xa8
	float mIndustrialCap;   // +0xac
	char pad_0xb0[0x0c];
	std::vector<float> mConnectionWeights;   // +0xbc
	float mAirportCommercialFactor;   // +0xc8
	float mSeaportIndustrialFactor;   // +0xcc
	float mTrafficFactor;   // +0xd0
	float mAirportIndustrialFactor;   // +0xd4
	float mSeaportCommercialFactor;   // +0xd8
};

#pragma code_seg(".text$006A3ED0")
// Recomputes the commercial and industrial demand caps from the connections to neighbour cities, the airport and the seaport.
void cSC4DemandSimulator::EvaluateConnectionUtilization()
{
	float previousCommercialCap = mCommercialCap;
	float previousIndustrialCap = mIndustrialCap;
	mIndustrialCap = 0.0f;
	mCommercialCap = 0.0f;

	tConnectionList allConnections;
	mNeighborsSimulator->GetAllConnections(allConnections);
	for (tConnectionList::iterator it = allConnections.begin(); it != allConnections.end(); it++)
	{
		cISC4NeighborConnection *connection = *it;
		switch (connection->GetType())
		{
		case 1:
		case 2:
		case 3:
		case 8:
		case 10:
		case 12:
		{
			cISC4TrafficSimulator *trafficSimulator = gTrafficSimulator;
			uint32_t arrived = trafficSimulator->GetTrafficArrived(connection->AsISCPropertyHolder(), 3);
			mIndustrialCap += arrived;
			break;
		}
		}
	}
	mIndustrialCap *= mTrafficFactor;

	tCityList connectedCities;
	mNeighborsSimulator->GetConnectedCities(connectedCities, 0);
	int cityCount = connectedCities.size();   // counted and not used, as in the original

	// Network 8 skips the cities that networks 3 and 12 already reach.
	tConnectionList connections3;
	std::set<cISC4RegionalCity *> cities3;
	mNeighborsSimulator->GetConnectionsOfType(3, connections3);
	for (tConnectionList::iterator it = connections3.begin(); it != connections3.end(); it++)
	{
		cISC4RegionalCity *city = (*it)->GetCityOnOtherSideOfConnection();
		cities3.insert(city);
	}
	tConnectionList connections12;
	mNeighborsSimulator->GetConnectionsOfType(12, connections12);
	for (tConnectionList::iterator it = connections12.begin(); it != connections12.end(); it++)
	{
		cISC4RegionalCity *city = (*it)->GetCityOnOtherSideOfConnection();
		cities3.insert(city);
	}
	int count3 = connections3.size() + cities3.size();
	if (count3 < 1)
		count3 = 1;

	tConnectionList connections8;
	std::set<cISC4RegionalCity *> cities8;
	mNeighborsSimulator->GetConnectionsOfType(8, connections8);
	for (tConnectionList::iterator it = connections8.begin(); it != connections8.end(); it++)
	{
		cISC4RegionalCity *city = (*it)->GetCityOnOtherSideOfConnection();
		if (!Contains(cities3, city))
			cities8.insert(city);
	}
	int count8 = connections8.size() + cities8.size();
	if (count8 < 1)
		count8 = 1;

	tConnectionList connections2;
	std::set<cISC4RegionalCity *> cities2;
	mNeighborsSimulator->GetConnectionsOfType(2, connections2);
	for (tConnectionList::iterator it = connections2.begin(); it != connections2.end(); it++)
	{
		cISC4RegionalCity *city = (*it)->GetCityOnOtherSideOfConnection();
		if (!Contains(cities3, city) || !Contains(cities8, city))
			cities2.insert(city);
	}
	int count2 = connections2.size() + cities2.size();
	if (count2 < 1)
		count2 = 1;

	tConnectionList connections10;
	std::set<cISC4RegionalCity *> cities10;
	mNeighborsSimulator->GetConnectionsOfType(10, connections10);
	for (tConnectionList::iterator it = connections10.begin(); it != connections10.end(); it++)
	{
		cISC4RegionalCity *city = (*it)->GetCityOnOtherSideOfConnection();
		if (!Contains(cities3, city) || !Contains(cities8, city) || !Contains(cities2, city))
			cities10.insert(city);
	}
	int count10 = connections10.size() + cities10.size();
	if (count10 < 1)
		count10 = 1;

	tConnectionList connections1;
	std::set<cISC4RegionalCity *> cities1;
	mNeighborsSimulator->GetConnectionsOfType(1, connections1);
	for (tConnectionList::iterator it = connections1.begin(); it != connections1.end(); it++)
	{
		cISC4RegionalCity *city = (*it)->GetCityOnOtherSideOfConnection();
		cities1.insert(city);
	}
	int count1 = connections1.size() + cities1.size();
	if (count1 < 1)
		count1 = 1;

	tConnectionList connections7;
	std::set<cISC4RegionalCity *> cities7;
	mNeighborsSimulator->GetConnectionsOfType(7, connections7);
	for (tConnectionList::iterator it = connections7.begin(); it != connections7.end(); it++)
	{
		cISC4RegionalCity *city = (*it)->GetCityOnOtherSideOfConnection();
		cities7.insert(city);
	}
	tConnectionList connections11;
	mNeighborsSimulator->GetConnectionsOfType(11, connections11);
	for (tConnectionList::iterator it = connections11.begin(); it != connections11.end(); it++)
	{
		cISC4RegionalCity *city = (*it)->GetCityOnOtherSideOfConnection();
		cities7.insert(city);
	}
	tConnectionList connections6;
	mNeighborsSimulator->GetConnectionsOfType(6, connections6);
	for (tConnectionList::iterator it = connections6.begin(); it != connections6.end(); it++)
	{
		cISC4RegionalCity *city = (*it)->GetCityOnOtherSideOfConnection();
		cities7.insert(city);
	}
	int count7 = connections7.size() + connections6.size() + cities7.size();
	if (count7 < 1)
		count7 = 1;

	// 1.442695f = 1 / ln 2: the sum of the weighted base 2 logarithms
	// (log on doubles: with logf the three terms of count7 above are added in another order; the logarithm itself comes out the same)
	mCommercialCap += ((float)log((double)count2) * mConnectionWeights[0] + (float)log((double)count7) * mConnectionWeights[7]
		+ (float)log((double)count1) * mConnectionWeights[1] + (float)log((double)count10) * mConnectionWeights[11]
		+ (float)log((double)count8) * mConnectionWeights[6] + (float)log((double)count3) * mConnectionWeights[2]) * 1.44269504f;

	float airportTrips = mCity->GetAirportDeveloper()->GetNumAirportTrips();
	mCommercialCap += airportTrips * mAirportCommercialFactor;
	mIndustrialCap += airportTrips * mAirportIndustrialFactor;
	float seaportTrips = mCity->GetSeaportDeveloper()->GetNumSeaportTrips();
	mIndustrialCap += seaportTrips * mSeaportIndustrialFactor;
	mCommercialCap += seaportTrips * mSeaportCommercialFactor;

	float industrialChange = mIndustrialCap - previousIndustrialCap;
	mDemands[0x4800]->AddToSupplyValue(industrialChange);
	mDemands[0x4900]->AddToSupplyValue(industrialChange);
	float commercialChange = mCommercialCap - previousCommercialCap;
	mDemands[0x3800]->AddToSupplyValue(commercialChange);
}
#pragma code_seg()
