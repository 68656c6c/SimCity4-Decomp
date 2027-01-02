#include "cRZFile.h"
#include "cSC4WinSnapshotAlbum.h"

// Scrambles the text of source, or makes it readable again.
#pragma code_seg(".text$007B7F20")
bool cSC4WinSnapshotAlbum::UnObfuscateData(const cRZString &source, cRZString &result)
{
	cRZString text(source);
	for (uint32_t i = 0; i < text.size(); i++)
		text[i] ^= 0x7b;
	result = text;
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$007BA030")
bool cSC4WinSnapshotAlbum::SaveInformationOfStandardFile(const cRZString &path, const cRZString &information)
{
	cRZString infoPath;
	cRZString scrambled;
	get_path_for_info_file(path, infoPath);
	UnObfuscateData(information, scrambled);
	cRZFile file(infoPath);
	if (file.Open(2, 3, 1))
	{
		file.SetLength(0);
		file.SeekToPosition(0);
		file.Write(scrambled.begin(), scrambled.size());
		file.Close();
		return true;
	}
	return false;
}
#pragma code_seg()
