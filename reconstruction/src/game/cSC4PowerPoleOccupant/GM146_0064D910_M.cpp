#include "cSC4PowerPoleOccupant.h"

// SetDefaultExemplar() in the Mac builds. Another exemplar means another model with other connection points, so all wires are made again.
#pragma code_seg(".text$0064D910")
void cSC4PowerPoleOccupant::SetResExemplar(cISCResExemplar *newExemplar)
{
	if (newExemplar != GetResExemplar())
	{
		exemplar = newExemplar;
		LoadModel();
		InitConnectionPoints();
		std::vector<tConnection>::iterator connection = connections.begin();
		std::vector<tConnection>::iterator last = connections.end();
		for (; connection != last; ++connection)
		{
			UpdateConnection(connection->pole);
			connection->pole->UpdateConnection(this);
		}
	}
}
#pragma code_seg()
