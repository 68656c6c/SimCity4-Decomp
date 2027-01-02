#include <map>
#include "cIGZOStream.h"
#include "cISC4Ordinance.h"
#include "cSC4OrdinanceSimulator.h"
#include "SC4LoadSave.h"

class cSC4OrdinanceSimulator_0080D780 : public cSC4OrdinanceSimulator
{
public:
	virtual bool Write(cIGZOStream &stream);

private:
	char pad_0x0c[0xc];
	int64_t field_0x18;
	int64_t field_0x20;
	int64_t field_0x28;
	std::map<uint32_t, cISC4Ordinance *> ordinances;   // +0x30
};

#pragma code_seg(".text$0080D780")
bool cSC4OrdinanceSimulator_0080D780::Write(cIGZOStream &stream)
{
	stream.SetUint16(4);
	stream.SetSint64(field_0x18);
	stream.SetSint64(field_0x20);
	stream.SetUint32(ordinances.size());
	std::map<uint32_t, cISC4Ordinance *>::iterator end = ordinances.end();
	for (std::map<uint32_t, cISC4Ordinance *>::iterator it = ordinances.begin(); it != end; ++it)
		SC4WriteGZSerializable(stream, (*it).second);
	stream.SetSint64(field_0x28);
	return !stream.GetError();
}
#pragma code_seg()
