#include "SC4LoadSave.h"
#include "cIGZOStream.h"
#include "cISC4NetworkOccupant.h"
#include "cSC4TrafficAutomaton.h"
#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004B1CE0")
bool cSC4TrafficNetworkMap::Write(cIGZOStream &stream)
{
	stream.SetUint16(7);
	uint32_t cells = cellCountZ * cellCountX;
	stream.SetUint32(cells);
	uint32_t tileCount = 0;
	for (uint32_t i = 0; i < cells; i++)
	{
		for (TileInfo *tile = tiles[i]; tile; tile = tile->next)
			++tileCount;
	}
	stream.SetUint32(tileCount);
	for (uint32_t cell = 0; cell < cells; cell++)
	{
		for (TileInfo *tile = tiles[cell]; tile; tile = tile->next)
		{
			stream.SetUint32(cell);
			SC4WriteGZSerializable(stream, tile->occupant);
			uint32_t layers = tile->layers.size();
			stream.SetUint32(layers);
			for (uint32_t layer = 0; layer < layers; layer++)
			{
				stream.SetUint32(layer);
				const std::vector<LaneTickEntry> &lanes = tile->layers[layer];
				stream.SetUint32(lanes.size());
				for (std::vector<LaneTickEntry>::const_iterator it = lanes.begin(); it != lanes.end(); ++it)
				{
					stream.SetUint32(it->pathKey);
					stream.SetFloat32(it->laneTick);
				}
			}
			stream.SetUint32(tile->automata.size());
			for (std::list<cSC4TrafficAutomaton *>::const_iterator it = tile->automata.begin(); it != tile->automata.end(); ++it)
				SC4WriteGZSerializable(stream, static_cast<cISC4Automaton *>(*it));
			stream << false;
			stream.SetUint32(tile->zoneMask);
			stream.SetUint32(tile->wealthMask);
			stream.SetUint32(tile->purposeMask);
			for (int side = 0; side < 4; side++)
			{
				stream.SetFloat32((float)tile->traffic[side]);
				for (int j = 0; j < 4; j++)
					stream.SetUint16(tile->turns[side][j]);
			}
			stream.SetUint16(0);
			uint32_t pathTypes = tile->pathTypes.size();
			stream.SetUint32(pathTypes);
			for (uint32_t k = 0; k < pathTypes; k++)
			{
				const FrequencyEntry &entry = tile->pathTypes[k];
				stream.SetSint32(entry.pathType);
				stream.SetFloat32(entry.autosPerSecond);
				stream.SetUint16(entry.automataCount);
			}
		}
	}

	stream.SetUint32(intersections.size());
	IntersectionMap::const_iterator crossing;
	for (crossing = intersections.begin(); crossing != intersections.end(); ++crossing)
	{
		SC4WriteGZSerializable(stream, (*crossing).first);
		const IntersectionArray &intersection = (*crossing).second;
		stream << intersection.field_0x50;
		stream.SetUint32(intersection.trains.size());
		std::list<cSC4TrafficAutomaton *>::const_iterator end = intersection.trains.end();
		for (std::list<cSC4TrafficAutomaton *>::const_iterator train = intersection.trains.begin(); train != end; ++train)
			SC4WriteGZSerializable(stream, static_cast<cISC4Automaton *>(*train));
		for (int k = 0; k < 4; k++)
		{
			const IntersectionInfo &side = intersection.sides[k];
			stream.SetUint32(side.type);
			stream << side.isOpen;
			stream.SetFloat32(side.openTime);
			stream.SetFloat32(side.closedTime);
			stream.SetFloat32(side.timeLeft);
		}
	}

	stream.SetUint32(unusableRoads.size());
	UnusableRoadsMap::const_iterator unusable;
	for (unusable = unusableRoads.begin(); unusable != unusableRoads.end(); ++unusable)
	{
		stream.SetUint32((*unusable).first);
		const std::vector<cISC4NetworkOccupant *> &roads = (*unusable).second;
		stream.SetUint32(roads.size());
		for (std::vector<cISC4NetworkOccupant *>::const_iterator road = roads.begin(); road != roads.end(); ++road)
			SC4WriteGZSerializable(stream, *road);
	}

	stream.SetSint32(visibleCells.left);
	stream.SetSint32(visibleCells.top);
	stream.SetSint32(visibleCells.right);
	stream.SetSint32(visibleCells.bottom);
	stream.SetFloat32(roadTimer);
	stream << roadPhase;
	stream.SetFloat32(avenueTimer);
	stream << avenuePhase;

	stream.SetUint32(trainJunctions.size());
	TrainJunctionMap::const_iterator it;
	for (it = trainJunctions.begin(); it != trainJunctions.end(); ++it)
	{
		const TrainJunctionArray &junction = (*it).second;   // address taken before the key is written
		SC4WriteGZSerializable(stream, (*it).first);
		for (int k = 0; k < 4; k++)
		{
			const TrainJunctionSide &side = junction.sides[k];
			uint32_t count = side.pathKeys.size();
			stream.SetUint32(count);
			for (uint32_t i = 0; i < count; i++)
				stream.SetUint32(side.pathKeys[i]);
			stream.SetUint16(side.current);
		}
	}
	return !stream.GetError();
}
#pragma code_seg()
