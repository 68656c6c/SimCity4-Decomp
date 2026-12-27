// flags: o1
// The sound stream's refill (names inferred): when the DirectSound play cursor
// has left the chunk at the write position, fill that chunk from the source
// (rewinding when looping, padding with silence at the end) or with silence
// while the stream plays out, and advance the write position. Once the
// data has been played or read completely, the stream is stopped.
#include <string.h>
#include "gzcom.h"

class cRZCriticalSection
{
public:
	virtual ~cRZCriticalSection();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
private:
	void *platformData;
};
class cRZCriticalSectionHolder
{
public:
	cRZCriticalSectionHolder(cRZCriticalSection &cs);   // 0x0048C9F0
	~cRZCriticalSectionHolder() { cs->Unlock(); }
private:
	const void *vtable;
	cRZCriticalSection *cs;
};
extern cRZCriticalSection gSndCS_00877177;   // 0x00B54098

// the DirectSound buffer (COM, only the methods used here)
struct IDirectSoundBuffer_00877177
{
	virtual long __stdcall QueryInterface(const void *iid, void **out);
	virtual uint32_t __stdcall AddRef();
	virtual uint32_t __stdcall Release();
	virtual long __stdcall GetCaps_00877177(void *caps);
	virtual long __stdcall GetCurrentPosition(uint32_t *play, uint32_t *write);
	virtual long __stdcall GetFormat_00877177(void *fmt, uint32_t size, uint32_t *written);
	virtual long __stdcall GetVolume_00877177(long *volume);
	virtual long __stdcall GetPan_00877177(long *pan);
	virtual long __stdcall GetFrequency_00877177(uint32_t *freq);
	virtual long __stdcall GetStatus_00877177(uint32_t *status);
	virtual long __stdcall Initialize(void *ds, const void *desc);
	virtual long __stdcall Lock(uint32_t offset, uint32_t bytes, void **ptr1, uint32_t *bytes1, void **ptr2, uint32_t *bytes2, uint32_t flags);
	virtual long __stdcall Play_00877177(uint32_t reserved, uint32_t priority, uint32_t flags);
	virtual long __stdcall SetCurrentPosition_00877177(uint32_t pos);
	virtual long __stdcall SetFormat_00877177(const void *fmt);
	virtual long __stdcall SetVolume_00877177(long volume);
	virtual long __stdcall SetPan_00877177(long pan);
	virtual long __stdcall SetFrequency_00877177(uint32_t freq);
	virtual long __stdcall Stop_00877177();
	virtual long __stdcall Unlock(void *ptr1, uint32_t bytes1, void *ptr2, uint32_t bytes2);
};

class cISndSource_00877177
{
public:
	virtual void vfn_0x0_00877177(); virtual void vfn_0x4_00877177(); virtual void vfn_0x8_00877177(); virtual void vfn_0xc_00877177();
	virtual void vfn_0x10_00877177(); virtual void vfn_0x14_00877177(); virtual void vfn_0x18_00877177(); virtual void vfn_0x1c_00877177();
	virtual void vfn_0x20_00877177(); virtual void vfn_0x24_00877177(); virtual void vfn_0x28_00877177(); virtual void vfn_0x2c_00877177();
	virtual void vfn_0x30_00877177(); virtual void vfn_0x34_00877177();
	virtual uint32_t Read(void *dst, uint32_t bytes);   // +0x38
	virtual void Rewind();                              // +0x3c
};

struct sSndStreamState_00877177
{
	cISndSource_00877177 *source;    // +0x00
	uint32_t bufferSize;    // +0x04
	uint32_t chunkSize;     // +0x08
	uint32_t writePos;      // +0x0c
	uint32_t lastPlayPos;   // +0x10
	uint32_t bytesRead;     // +0x14
	uint32_t bytesPlayed;   // +0x18
	int endOfData;          // +0x1c
	int playingOut;         // +0x20
	int chunksLeft;         // +0x24
	uint8_t pad_0x28[0x38 - 0x28];
	int busy;               // +0x38
};

// The sound buffer class with the vtable at 0x00AC2C88
class cSndBuffer_00877177
{
public:
	virtual void vfn_0x0_00877177();
	virtual void vfn_0x4_00877177();
	virtual void vfn_0x8_00877177();
	virtual void vfn_0xc_00877177();
	virtual void vfn_0x10_00877177();
	virtual void vfn_0x14_00877177();
	virtual void vfn_0x18_00877177();
	virtual void vfn_0x1c_00877177();
	virtual void vfn_0x20_00877177();
	virtual void vfn_0x24_00877177();
	virtual void vfn_0x28_00877177();
	virtual void vfn_0x2c_00877177();
	virtual void vfn_0x30_00877177();
	virtual void vfn_0x34_00877177();
	virtual void vfn_0x38_00877177();
	virtual void vfn_0x3c_00877177();
	virtual void vfn_0x40_00877177();
	virtual void vfn_0x44_00877177();
	virtual void vfn_0x48_00877177();
	virtual void vfn_0x4c_00877177();
	virtual void vfn_0x50_00877177();
	virtual void vfn_0x54_00877177();
	virtual void vfn_0x58_00877177();
	virtual void vfn_0x5c_00877177();
	virtual void vfn_0x60_00877177();
	virtual void vfn_0x64_00877177();
	virtual void vfn_0x68_00877177();
	virtual void vfn_0x6c_00877177();
	virtual void vfn_0x70_00877177();
	virtual void vfn_0x74_00877177();
	virtual void vfn_0x78_00877177();
	virtual void vfn_0x7c_00877177();
	virtual void vfn_0x80_00877177();
	virtual void vfn_0x84_00877177();
	virtual void vfn_0x88_00877177();
	virtual void vfn_0x8c_00877177();
	virtual void vfn_0x90_00877177();
	virtual void vfn_0x94_00877177();
	virtual void vfn_0x98_00877177();
	virtual void vfn_0x9c_00877177();
	virtual void vfn_0xa0_00877177();
	virtual void vfn_0xa4_00877177();
	virtual void vfn_0xa8_00877177();
	virtual void vfn_0xac_00877177();
	virtual void vfn_0xb0_00877177();
	virtual void vfn_0xb4_00877177();
	virtual void vfn_0xb8_00877177();
	virtual bool StopStream_00877177();   // +0xbc, 0x00876E76: stops the buffer and releases the source
	void Refill();

	uint8_t pad_0x4[0x48 - 4];
	bool looping;                      // +0x48
	uint8_t pad_0x49[0x64 - 0x49];
	cRZCriticalSection lock;           // +0x64
	uint8_t pad_0x6c[0x80 - 0x6c];
	IDirectSoundBuffer_00877177 *buffer;        // +0x80
	uint8_t pad_0x84[0xb2 - 0x84];
	uint16_t bitsPerSample;            // +0xb2
	uint8_t pad_0xb4[0xb8 - 0xb4];
	sSndStreamState_00877177 *stream;           // +0xb8
};

#pragma code_seg(".text$00877177")
void cSndBuffer_00877177::Refill()
{
	{
		// waits for the owner of the global sound lock, without keeping it
		cRZCriticalSectionHolder globalLock_00877177(gSndCS_00877177);
	}
	{
		cRZCriticalSectionHolder holder_00877177(lock);
		if (stream && !stream->busy)
		{
			stream->busy = 1;

			uint32_t playPos, writeCursor;
			buffer->GetCurrentPosition(&playPos, &writeCursor);
			if (stream->writePos > playPos || stream->writePos + stream->chunkSize <= playPos)
			{
				if (playPos < stream->lastPlayPos)
					stream->bytesPlayed += stream->bufferSize - stream->lastPlayPos + playPos;
				else
					stream->bytesPlayed += playPos - stream->lastPlayPos;
				stream->lastPlayPos = playPos;

				void *ptr1, *ptr2;
				uint32_t bytes1, bytes2;
				if (stream->playingOut)
				{
					if (stream->chunksLeft != 0)
					{
						stream->chunksLeft--;
						if (stream->chunksLeft <= 1)
						{
							goto done;
						}
						if (buffer->Lock(stream->writePos, stream->chunkSize, &ptr1, &bytes1, &ptr2, &bytes2, 0) != 0)
						{
							goto done;
						}
						memset(ptr1, bitsPerSample == 8 ? 0x80 : 0, bytes1);
						memset(ptr2, bitsPerSample == 8 ? 0x80 : 0, bytes2);
					}
					else
					{
						if (looping)
							return;
						if (stream->bytesPlayed > stream->bytesRead)
							StopStream_00877177();
						goto done;
					}
				}
				else
				{
					if (!stream->source ||
					    buffer->Lock(stream->writePos, stream->chunkSize, &ptr1, &bytes1, &ptr2, &bytes2, 0) != 0)
					{
						goto done;
					}
					if (bytes1)
					{
						if (!stream->endOfData)
						{
							uint32_t bytesRead = stream->source->Read(ptr1, bytes1);
							stream->bytesRead += bytesRead;
							if (bytesRead < bytes1)
							{
								if (!looping)
								{
									stream->playingOut = 1;
									memset((char *)ptr1 + bytesRead, bitsPerSample == 8 ? 0x80 : 0, bytes1 - bytesRead);
									if (playPos > stream->writePos)
										stream->chunksLeft = (stream->writePos + stream->bufferSize - playPos) / stream->chunkSize;
									else
										stream->chunksLeft = (stream->writePos - playPos) / stream->chunkSize;
								}
								else
								{
									char *dst = (char *)ptr1;
									do
									{
										bytes1 -= bytesRead;
										dst += bytesRead;
										stream->source->Rewind();
										bytesRead = stream->source->Read(dst, bytes1);
										stream->bytesRead += bytesRead;
									} while (bytesRead < bytes1);
								}
							}
						}
						else
							memset(ptr1, bitsPerSample == 8 ? 0x80 : 0, bytes1);
					}
					if (bytes2)
					{
						if (!stream->endOfData)
						{
							uint32_t bytesRead = stream->source->Read(ptr2, bytes2);
							stream->bytesRead += bytesRead;
							if (bytesRead == 0)
							{
								buffer->Unlock(ptr1, bytes1, ptr2, bytes2);
								stream->endOfData = 1;
								StopStream_00877177();
								goto done;
							}
							if (bytesRead < bytes2)
							{
								if (!looping)
								{
									if (bitsPerSample == 8)
										memset((char *)ptr2 + bytesRead, 0x80, bytes2 - bytesRead);
									else if (bitsPerSample == 16)
										memset((char *)ptr2 + bytesRead, 0, bytes2 - bytesRead);
									stream->playingOut = 1;
									if (playPos > stream->writePos)
										stream->chunksLeft = (stream->writePos + stream->bufferSize - playPos) / stream->chunkSize;
									else
										stream->chunksLeft = (stream->writePos - playPos) / stream->chunkSize;
								}
								else
								{
									char *dst = (char *)ptr2;
									do
									{
										bytes2 -= bytesRead;
										dst += bytesRead;
										stream->source->Rewind();
										bytesRead = stream->source->Read(dst, bytes2);
										stream->bytesRead += bytesRead;
									} while (bytesRead < bytes2);
								}
							}
						}
						else
							memset(ptr2, bitsPerSample == 8 ? 0x80 : 0, bytes2);
					}
				}
				buffer->Unlock(ptr1, bytes1, ptr2, bytes2);
				stream->writePos += stream->chunkSize;
				if (stream->writePos >= stream->bufferSize)
					stream->writePos -= stream->bufferSize;
			}
	done:
			stream->busy = 0;
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
