#ifndef SC4_CDX7TEXTABLE_H
#define SC4_CDX7TEXTABLE_H

struct sTexEntry;

typedef int i32;
typedef unsigned int u32;
typedef unsigned char u8;

// vector<sTexEntry> head
struct cDX7TexTable
{
	sTexEntry *begin;
	sTexEntry *end;

	i32 IsValid(u32 index);
	u8 GetFlagC4(u32 index);
	u8 GetFlagC5(u32 index);   // 0x008DE810
	void SetFlagC5(u32 index, u8 v);
	void GetParamsC6C7(u32 index, u8 *a, u8 *b);   // 0x008DE850
	void SetParamC6(u32 index, u8 v);
	void SetParamC7(u32 index, u8 v);
	u8 GetParamC8(u32 index);   // 0x008DE8C0
	void SetParamC8(u32 index, u8 v);
	void GetSize(u32 index, u32 *width, u32 *height);
};

#endif
