#ifndef SC4_SC4LOADSAVE_H
#define SC4_SC4LOADSAVE_H
// Reads and writes the values of a savegame. The name of the header is that of the Mac builds (SC4Lib/h/SC4LoadSave.h); there the operators are
// in SC4LoadSaveHelp.cpp. The Mac symbols give the names and arguments (names/mac64_pairs.tsv, names/mac64_pairs_2.tsv), except where a line says so.
// Each operator returns the stream. The two for RandomIterator are in RandomIterator.h.
#include <list>
#include <vector>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "gzcom.h"

class cIGZIStream;
class cIGZOStream;
class cISC4Occupant;
class cRZDate;
class cRZRandom;
class cRZTimer;
class cSC4ResponseCurve;
struct cGZPersistResourceKey;
struct cRZRect;
struct cS3DBox3;
struct cS3DMatrix3;
struct cS3DTransform;
struct cS3DVector2;
struct cS3DVector3;

typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > SC4OccupantList;   // our name; an ilist on the Mac

bool SC4ReadGZSerializable(cIGZIStream &stream, uint32_t interfaceID, void **object, bool);   // 0x005D9730
bool SC4WriteGZSerializable(cIGZOStream &stream, const cIGZUnknown *object);                  // 0x005D99A0

cIGZIStream &operator>>(cIGZIStream &stream, bool &value);                                 // 0x005D9FA0
cIGZOStream &operator<<(cIGZOStream &stream, bool value);                                  // 0x005D9FD0
cIGZIStream &operator>>(cIGZIStream &stream, cRZRect &rect);                               // 0x005D9FF0
cIGZOStream &operator<<(cIGZOStream &stream, const cRZRect &rect);                         // 0x005DA030
cIGZIStream &operator>>(cIGZIStream &stream, cGZPersistResourceKey &key);                  // 0x005DA070
cIGZOStream &operator<<(cIGZOStream &stream, const cGZPersistResourceKey &key);            // 0x005DA0A0
cIGZIStream &operator>>(cIGZIStream &stream, cRZDate &date);                               // 0x005DA170
cIGZOStream &operator<<(cIGZOStream &stream, const cRZDate &date);                         // 0x005DA1A0
cIGZIStream &operator>>(cIGZIStream &stream, cRZTimer &timer);                             // 0x005DA1C0
cIGZOStream &operator<<(cIGZOStream &stream, cRZTimer &timer);                             // 0x005DA240, const on the Mac: the getters of cRZTimer.h are not
cIGZIStream &operator>>(cIGZIStream &stream, cRZRandom &random);                           // 0x005DA2A0
cIGZOStream &operator<<(cIGZOStream &stream, const cRZRandom &random);                     // 0x005DA2E0
cIGZIStream &operator>>(cIGZIStream &stream, cS3DVector2 &vector);                         // 0x005DA4F0
cIGZOStream &operator<<(cIGZOStream &stream, const cS3DVector2 &vector);                   // 0x005DA520
cIGZIStream &operator>>(cIGZIStream &stream, cS3DVector3 &vector);                         // 0x005DA550
cIGZOStream &operator<<(cIGZOStream &stream, const cS3DVector3 &vector);                   // 0x005DA580
cIGZIStream &operator>>(cIGZIStream &stream, cS3DBox3 &box);                               // 0x005DA5B0, cS3DBoundingBox on the Mac
cIGZOStream &operator<<(cIGZOStream &stream, const cS3DBox3 &box);                         // 0x005DA600
cIGZIStream &operator>>(cIGZIStream &stream, cS3DMatrix3 &matrix);                         // 0x005DA650, not in the Mac tables: our guess from its caller 0x005DA710
cIGZIStream &operator>>(cIGZIStream &stream, cS3DTransform &transform);                    // 0x005DA710
cIGZOStream &operator<<(cIGZOStream &stream, const std::vector<std::vector<bool> > &rows);      // 0x005DAC40
cIGZOStream &operator<<(cIGZOStream &stream, const std::vector<float> &values);                 // 0x005DAD50
cIGZOStream &operator<<(cIGZOStream &stream, const std::vector<uint8_t> &values);               // 0x005DADA0
cIGZOStream &operator<<(cIGZOStream &stream, const std::vector<std::vector<uint8_t> > &rows);   // 0x005DADE0
cIGZOStream &operator<<(cIGZOStream &stream, const std::vector<uint32_t> &values);              // 0x005DAEA0
cIGZOStream &operator<<(cIGZOStream &stream, const SC4OccupantList &occupants);                 // 0x005DAFF0
cIGZOStream &operator<<(cIGZOStream &stream, const cSC4ResponseCurve &curve);                   // 0x005DB190
cIGZIStream &operator>>(cIGZIStream &stream, std::vector<uint32_t> &values);                    // 0x005DB350
cIGZIStream &operator>>(cIGZIStream &stream, SC4OccupantList &occupants);                       // 0x005DB3C0
cIGZIStream &operator>>(cIGZIStream &stream, std::vector<uint8_t> &values);                     // 0x005DB520
cIGZIStream &operator>>(cIGZIStream &stream, cSC4ResponseCurve &curve);                         // 0x005DB5D0
cIGZIStream &operator>>(cIGZIStream &stream, std::vector<std::vector<uint8_t> > &rows);         // 0x005DB9B0
cIGZIStream &operator>>(cIGZIStream &stream, std::vector<std::vector<bool> > &rows);            // 0x005DBAE0

#endif
