// cSC4WinSnapshotAlbum::AddGraphic: copies a picture into the city's album and shows it there.
// Inferred: that the two conditions isInAlbum and isCopied have names. They leave no code; the growth of the string in path += fileName
// depends on the number of named locals, and any two such locals (here, for the title or the description) give the same exact code.
// currentDirectory is set and never read, as in the game.
#include <list>
#include <vector>
#include <algorithm>
#include <string>
#include "cRZString.h"
#include "cRZFile.h"

bool RZPathDirectory(const cIGZString &path, cIGZString &out);                      // 0x0091A847
bool RZPathStem(const cIGZString &path, cIGZString &out, bool withExtension);       // 0x0091A93D
void SC4SanitizeFileName(const cIGZString &name, cIGZString &result);                       // 0x005F9BF0
void SC4LimitStringLength(const cIGZString &source, cIGZString &result, uint32_t length);   // 0x005F8970
extern const char *DAT_00b0dbf0;   // format of the directory name

class cSC4WinSnapshotAlbum
{
public:
	bool AddGraphic(const cRZString &sourceFile, const cRZString &title, const cRZString &description, const cIGZString &cityName, uint32_t cityID,
		bool deleteSource);

private:
	bool AlbumExists(const cRZString &name, uint32_t cityID);                       // 0x007B7990
	bool CreateAlbum(const cRZString &name, uint32_t cityID);                       // 0x007BB320
	bool MakeUniqueFileName(const cRZString &directory, cRZString &name);           // 0x007B7F90
	void SetGraphicTitle(const cRZString &path, const cRZString &title);            // 0x007BA030
	void SetGraphicDescription(const cRZString &path, const cRZString &description);   // 0x007BA300
	bool GoToAlbum(const cRZString &name, uint32_t cityID, bool create);            // 0x007BD200
	bool RefreshGraphicList(bool *changed);                                         // 0x007BBD70
	bool GoToGraphic(const cRZString &name);                                        // 0x007BA780

	char pad_0x00[0x40];
	cRZString mAlbumRoot;                        // +0x40
	std::vector<cRZString> mAlbums;              // +0x54
	cRZString mCurrentAlbum;                     // +0x60
};

#pragma code_seg(".text$007BD3D0")
bool cSC4WinSnapshotAlbum::AddGraphic(const cRZString &sourceFile, const cRZString &title, const cRZString &description, const cIGZString &cityName,
	uint32_t cityID, bool deleteSource)
{
	cRZString albumTitle;
	SC4SanitizeFileName(cityName, albumTitle);
	SC4LimitStringLength(albumTitle, albumTitle, 0x30);
	if (!AlbumExists(albumTitle, cityID) && !CreateAlbum(albumTitle, cityID))
	{
		if (deleteSource)
			cRZFile::Remove(sourceFile);
		return false;
	}
	bool result = false;
	cRZString sourceDirectory;
	cRZString currentDirectory;
	cRZString albumName;
	cRZString albumDirectory;
	cRZString path;
	cRZString fileName;
	RZPathDirectory(sourceFile, sourceDirectory);
	currentDirectory = mAlbumRoot + mCurrentAlbum;
	albumName.Sprintf(DAT_00b0dbf0, albumTitle.c_str(), cityID);
	albumName += '\\';
	albumDirectory = mAlbumRoot + albumName;
	bool isInAlbum = sourceDirectory == albumDirectory;
	if (isInAlbum)
	{
		RZPathStem(sourceFile, fileName, true);
		path = sourceFile;
		result = true;
	}
	else if (MakeUniqueFileName(albumDirectory, fileName))
	{
		path = albumDirectory;
		path += fileName;
		bool isCopied = cRZFile::Copy(sourceFile, path, true);
		if (isCopied)
		{
			if (deleteSource)
				cRZFile::Remove(sourceFile);
			result = true;
		}
	}
	if (result)
	{
		if (title.empty())
			SetGraphicTitle(path, fileName);
		else
			SetGraphicTitle(path, title);
		if (!description.empty())
			SetGraphicDescription(path, description);
		GoToAlbum(albumTitle, cityID, true);
		RefreshGraphicList(0);
		GoToGraphic(fileName);
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
