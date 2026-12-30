// flags: o2
// cRZURL_00821C60::cRZURL_00821C60(const cRZString &): the entry is 0x821C60 (the ledger lists its 9-byte head and 0x821C69 as two functions).
#include <string.h>
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

class cRZURL_00821C60
{
public:
	cRZURL_00821C60(const cRZString &url);

private:
	bool mAllowRelative_00821C60;	// 0x00
	bool mField_0x01_00821C60;
	int mSchemeType_00821C60;	// 0x04
	cRZString mUrl_00821C60;	// 0x08
	cRZString mScheme;	// 0x1c
	cRZString mUsername;	// 0x30
	cRZString mPassword;	// 0x44
	cRZString mField_0x58;
	cRZString mPath;	// 0x6c
	cRZString mParams;	// 0x80
	cRZString mQuery;	// 0x94
	cRZString mFragment;	// 0xa8
	int mField_0xbc_00821C60;
};

#pragma code_seg(".text$00821C60")
cRZURL_00821C60::cRZURL_00821C60(const cRZString &url)
	: mAllowRelative_00821C60(true), mField_0x01_00821C60(false), mSchemeType_00821C60(0), mUrl_00821C60(url), mField_0xbc_00821C60(0)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
