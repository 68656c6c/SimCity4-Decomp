#ifndef SC4_CSC4LOTCONFIGURATIONOBJECT_H
#define SC4_CSC4LOTCONFIGURATIONOBJECT_H

#include <vector>
#include "gzcom.h"

struct cSC4LotConfigurationObject
{
	cSC4LotConfigurationObject() {}
	cSC4LotConfigurationObject(const cSC4LotConfigurationObject &other);   // 0x004788D0
	~cSC4LotConfigurationObject();
	cSC4LotConfigurationObject &operator=(const cSC4LotConfigurationObject &);
	uint8_t type;
	uint8_t levelOfDetail;
	uint8_t orientation;
	unsigned char hasRotationFlag;
	float x, y, z;                               // +0x04
	float maximumX, maximumZ;                    // +0x10
	float minimumX, minimumZ;
	uint32_t id;                                 // +0x20
	uint32_t objectID;
	std::vector<uint32_t> parameters;            // +0x28
};

#endif
