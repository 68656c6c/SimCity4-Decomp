void __cdecl RZMemSet_00449010(void *dst, unsigned char value, unsigned int size);   // 0x0090FFB1

// The names of the members are not known.
struct tAudioFormatPreferences_00449010
{
	int unknown08;
	int unknown0c;
	int unknown10;
	int unknown14;
	int unknown18;
	int unknown1c;
	int unknown20;
	int unknown24;

	tAudioFormatPreferences_00449010()
		: unknown10(0), unknown24(0)
	{
		unknown08 = 800;
		unknown0c = 1;
		unknown14 = 1;
		unknown18 = 1;
		unknown1c = 1;
		unknown20 = 1;
	}
};

struct SC4AudioPreferences_00449010
{
	bool enabled;
	int bufferSize;
	tAudioFormatPreferences_00449010 format;   // +0x08
	unsigned char flags28[30];
	unsigned char flags46[30];
	bool flag64;
	bool flag65;
	bool flag66;

	SC4AudioPreferences_00449010();
};

#pragma code_seg(".text$00449010")
SC4AudioPreferences_00449010::SC4AudioPreferences_00449010()
	: enabled(true), bufferSize(1024)
{
	flag64 = false;
	flag65 = true;
	flag66 = true;
	RZMemSet_00449010(flags28, true, sizeof(flags28));
	RZMemSet_00449010(flags46, true, sizeof(flags46));
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
