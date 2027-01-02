// cSC4WinSnapshotAlbum::AddNewGraphic: copies a picture into the city's album and shows it there.
// Inferred: that the two conditions isInAlbum and isCopied have names. They leave no code; the growth of the string in path += fileName
// depends on the number of named locals, and any two such locals (here, for the information or the description) give the same exact code.
// currentDirectory is set and never read, as in the game.
#include "cRZFile.h"
#include "cSC4WinSnapshotAlbum.h"

bool GetPathDirectory(const cIGZString &path, cIGZString &out);                     // 0x0091A847
bool GetPathName(const cIGZString &path, cIGZString &out, bool withExtension);      // 0x0091A93D
void SC4SanitizeFileName(const cIGZString &name, cIGZString &result);                       // 0x005F9BF0
void SC4LimitStringLength(const cIGZString &source, cIGZString &result, uint32_t length);   // 0x005F8970
extern const char *DAT_00b0dbf0;   // format of the directory name

#pragma code_seg(".text$007BD3D0")
bool cSC4WinSnapshotAlbum::AddNewGraphic(const cRZString &sourceFile, const cRZString &information, const cRZString &description, const cRZString &cityName,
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
	GetPathDirectory(sourceFile, sourceDirectory);
	currentDirectory = albumRoot + currentAlbum;
	albumName.Sprintf(DAT_00b0dbf0, albumTitle.c_str(), cityID);
	albumName += '\\';
	albumDirectory = albumRoot + albumName;
	bool isInAlbum = sourceDirectory == albumDirectory;
	if (isInAlbum)
	{
		GetPathName(sourceFile, fileName, true);
		path = sourceFile;
		result = true;
	}
	else if (GetNewTempFileName(albumDirectory, fileName))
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
		if (information.empty())
			SaveInformationOfStandardFile(path, fileName);
		else
			SaveInformationOfStandardFile(path, information);
		if (!description.empty())
			SaveDescriptionOfFile(path, description);
		GoToAlbum(albumTitle, cityID, true);
		RefreshGraphicList(0);
		GoToGraphic(fileName);
	}
	return result;
}
#pragma code_seg()
