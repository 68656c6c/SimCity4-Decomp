#ifndef SC4_SC4PREFERENCES_H
#define SC4_SC4PREFERENCES_H
// SC4Preferences: the game preferences, 0x1734 bytes, kept by cSC4App and written to its preferences file as one block (0x0044BC50, 0x0044BDB0).
// The layout comes from the constructors 0x00449070 and 0x00449010. The names of the three classes are original, the names of the
// fields are ours; a field without a known meaning is named after its offset.
#include "gzcom.h"

struct SC4AudioPreferences   // 0x68 bytes, constructor 0x00449010
{
	bool soundEnabled;            // +0x00, command line switches "audio" and "sound"
	int32_t soundVolume;          // +0x04, in 1/1024
	int32_t musicVolume;          // +0x08, 800 at the start; both volumes: 0x004F35F0
	int32_t musicEnabled;         // +0x0C, command line switches "radio" and "music"
	int32_t field_0x10;
	int32_t field_0x14;
	int32_t field_0x18;
	int32_t field_0x1C;
	int32_t field_0x20;
	int32_t field_0x24;
	uint8_t songFlags_0x28[30];   // +0x28 and +0x46: one flag for each song of two lists, 0x004F35F0
	uint8_t songFlags_0x46[30];
	bool playListedSongs;         // +0x64, 0x004F35F0
	bool field_0x65;              // set together with soundEnabled; 0x004493B0 adds the second COM director only with it
	bool field_0x66;
};
typedef char SC4AudioPreferences_size_check[sizeof(SC4AudioPreferences) == 0x68 ? 1 : -1];

struct SC4VideoPreferences   // 0x28 bytes
{
	bool automatic;               // +0x00: Init (0x0044C320) fills the rest with GetAutoVideoPreferences and clears it
	uint8_t option_0x01;          // +0x01..+0x0A and +0x0C: options 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 and 10 of the property list (0x0044A1C0)
	uint8_t option_0x02;
	uint8_t option_0x03;
	uint8_t option_0x04;
	uint8_t showClouds;           // +0x05
	uint8_t option_0x06;
	uint8_t driver;               // +0x07: 0 software, 1 DirectX, 0xFF another one
	uint8_t option_0x08;
	uint8_t option_0x09;
	uint8_t option_0x0A;
	bool fullScreen;              // +0x0B, command line switches "f" and "w"
	uint8_t option_0x0C;
	uint32_t width;               // +0x10
	uint32_t height;              // +0x14
	uint32_t depth;               // +0x18
	uint8_t option_0x1C;          // option 15 of the property list
	int32_t field_0x20;
	int32_t field_0x24;
};
typedef char SC4VideoPreferences_size_check[sizeof(SC4VideoPreferences) == 0x28 ? 1 : -1];

class SC4Preferences
{
public:
	bool field_0x000;
	bool field_0x001;
	SC4AudioPreferences audio;    // +0x004
	char cityName[0x200];         // +0x06C, this and the next two: 0x007EB320
	char mayorName[0x200];        // +0x26C
	int32_t difficulty;           // +0x46C
	float simulatorSpeed;         // +0x470, 50 at the start, command line switch "sim"
	bool field_0x474;
	char pad_0x475[3];
	char field_0x478[16];
	char field_0x488[16];
	bool rddEnabled;              // +0x498, command line switch "RDD"
	char pad_0x499[3];
	bool field_0x49C;
	int32_t field_0x4A0;
	uint8_t pauseOnFocusLoss;     // +0x4A4, given to cSC4App::EnableFullGamePauseOnAppFocusLoss; command line switch "g" with a value that starts with p
	uint32_t language;            // +0x4A8
	char languageName[0x40];      // +0x4AC, command line switch "l" (63 characters)
	bool field_0x4EC;
	bool field_0x4ED;
	bool field_0x4EE;
	bool imeEnabled;              // +0x4EF, command line switch "IME"
	char field_0x4F0[0x960];
	int32_t field_0xE50;
	int32_t field_0xE54;
	char field_0xE58[100];
	char field_0xEBC[0x40];
	int32_t field_0xEFC;
	int32_t field_0xF00;
	bool showRegionGrid;          // +0xF04, this and the next two: 0x007AFAA0
	uint8_t showRegionNames;      // +0xF05
	uint8_t regionMapMode;        // +0xF06
	char pad_0xF07;
	bool field_0xF08;
	bool field_0xF09;
	bool field_0xF0A;
	bool showAdvicePopups;        // +0xF0B, 0x00763450
	SC4VideoPreferences video;    // +0xF0C
	int32_t tutorialIds[256];     // +0xF34, 0x004B5D80
	char field_0x1334[0x100];
	char field_0x1434[0x300];
};
typedef char SC4Preferences_size_check[sizeof(SC4Preferences) == 0x1734 ? 1 : -1];

#endif
