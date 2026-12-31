#ifndef SC4_CWAVESTREAM_H
#define SC4_CWAVESTREAM_H

#include "cRZString.h"
#include "gzcom.h"
#include "cRZFile.h"

class cMp3Decoder;

class cWaveStream : public cIGZUnknown
{
public:
	cWaveStream();   // 0x0094A4D8
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool SetName(const char *name);
	virtual void Slot4();
	virtual bool Slot5(const cIGZString &name);
	virtual void Slot6();
	virtual bool Open();
	virtual bool Close();
	virtual bool Slot9();
	virtual uint32_t Slot10();
	virtual void Slot11();
	virtual bool Slot12();
	virtual bool Slot13();
	virtual uint32_t Slot14(void *dest, int32_t size);
	virtual bool Slot15();
	virtual void *Slot16();
	virtual bool Slot17();
	virtual bool Slot18(bool v);
	virtual int32_t Slot19();
	virtual bool Slot20(uint32_t v);
	virtual ~cWaveStream();
	virtual void ClearFlag();

protected:
	uint32_t refCount;           // +0x04
	int32_t frame[6];           // +0x08: parsed header (valid, size, ?, channels, sample rate, bitrate)
	cRZFile file;                // +0x20
	cMp3Decoder *decoder;        // +0xA0
	void *buffer1;               // +0xA4
	void *buffer2;               // +0xA8
	void *ptrAC;
	void *ptrB0;
	uint8_t header[0x1000];      // +0xB4
	uint32_t field10B4;
	uint32_t field10B8;
	uint32_t field10BC;
	uint32_t field10C0;
	uint8_t pad10C4[4];
	uint16_t *field10C8;
	uint16_t *field10CC;
	bool opened;                 // +0x10D0
	cRZString name;              // +0x10D4
	bool flag10E8;
	bool flag10E9;
	uint8_t pad10EA[2];
	struct Format
	{
		uint16_t formatTag;          // +0x10EC
		uint16_t channels;           // +0x10EE
		uint32_t sampleRate;         // +0x10F0
		uint32_t avgBytesPerSec;     // +0x10F4
		uint16_t blockAlign;         // +0x10F8
		uint16_t bitsPerSample;      // +0x10FA
	} format;
	uint32_t field10FC;
	uint32_t field1100;
};

#endif
