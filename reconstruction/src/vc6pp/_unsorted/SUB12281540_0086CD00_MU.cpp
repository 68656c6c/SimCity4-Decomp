// flags: vc6pp
#include <string.h>
struct IDirectSoundBuffer_0086CD00 {
	virtual long __stdcall QueryInterface(); virtual long __stdcall AddRef(); virtual long __stdcall Release();
	virtual long __stdcall GetCaps(); virtual long __stdcall GetCurrentPosition(); virtual long __stdcall GetFormat();
	virtual long __stdcall GetVolume(); virtual long __stdcall GetPan(); virtual long __stdcall GetFrequency();
	virtual long __stdcall GetStatus(); virtual long __stdcall Initialize();
	virtual long __stdcall Lock(unsigned long offset, unsigned long bytes, void **ptr1, unsigned long *bytes1, void **ptr2, unsigned long *bytes2, unsigned long flags);
	virtual long __stdcall Play(unsigned long reserved, unsigned long priority, unsigned long flags);
	virtual long __stdcall SetCurrentPosition(); virtual long __stdcall SetFormat(); virtual long __stdcall SetVolume();
	virtual long __stdcall SetPan(); virtual long __stdcall SetFrequency(); virtual long __stdcall Stop();
	virtual long __stdcall Unlock(void *ptr1, unsigned long bytes1, void *ptr2, unsigned long bytes2);
};
struct OutputBuffer_0086CD00 {
	char pad_0x00[0x20];
	int streaming;		// 0x20
	int looping;		// 0x24
	char pad_0x28[8];
	int samples;		// 0x30
	int position;		// 0x34
	int pad_0x38;
	IDirectSoundBuffer_0086CD00 *buffer;	// 0x3c
};
void __cdecl FUN_0086CD90_0086CD00(OutputBuffer_0086CD00 *out);
#pragma code_seg(".text$0086CD00")
int __cdecl G179_F_0086CD00(OutputBuffer_0086CD00 *out)
{
	unsigned long flags;
	if (out->streaming) {
		void *data;
		unsigned long bytes;
		out->buffer->Lock(0, out->samples * 2, &data, &bytes, 0, 0, 0);
		memset(data, bytes, 0);	// the original swaps value and size, so nothing is cleared
		flags = 1;
		out->position = out->samples;
		out->buffer->Unlock(data, bytes, 0, 0);
	} else {
		flags = 2;
	}
	if (out->looping)
		flags |= 1;
	if (out->buffer->Play(0, 0, flags)) {
		FUN_0086CD90_0086CD00(out);
		return -1;
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
