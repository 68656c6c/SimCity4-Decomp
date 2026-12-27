//@@block 006D19F0
#include <list>
#include <algorithm>
#include "cRZAutoRefCount.h"

// Layout from the vtable calls here and in the integrated DeleteConnection_006D19F0 (006D17B0).
class cISC4NeighborConnection_006D19F0
{
public:
	virtual bool QueryInterface(unsigned int iid, void **out);
	virtual unsigned int AddRef();
	virtual unsigned int Release();
	virtual bool vfn_0x0C_006D19F0();
	virtual bool vfn_0x10_006D19F0();
	virtual int GetType();
};

struct ConnectionTypeIs_006D19F0
{
	ConnectionTypeIs_006D19F0(int t) : type(t) {}
	bool operator()(cRZAutoRefCount<cISC4NeighborConnection_006D19F0> connection) const { return connection->GetType() == type; }
	int type;
};

class cSC4NeighborsSimulator_006D19F0
{
public:
	void DeleteAllConnectionsOfType(int type);
	void DeleteConnection_006D19F0(cISC4NeighborConnection_006D19F0 *connection, bool notify);

	typedef std::list<cRZAutoRefCount<cISC4NeighborConnection_006D19F0> > ConnectionList_006D19F0;
	char pad_0x00[0x1c];
	ConnectionList_006D19F0 mConnections;
};

#pragma code_seg(".text$006D19F0")
void cSC4NeighborsSimulator_006D19F0::DeleteAllConnectionsOfType(int type)
{
	for (ConnectionList_006D19F0::iterator it = mConnections.begin(); it != mConnections.end(); ++it)
	{
		cISC4NeighborConnection_006D19F0 *connection = *it;
		if (connection->GetType() == type)
			DeleteConnection_006D19F0(connection, false);
	}
	mConnections.erase(std::remove_if(mConnections.begin(), mConnections.end(), ConnectionTypeIs_006D19F0(type)), mConnections.end());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
