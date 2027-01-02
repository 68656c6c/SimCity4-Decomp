#include "cIGZWinTextEdit.h"
#include "cRZFile.h"
#include "cSC4WinSnapshotAlbum.h"

bool RZFileRemove_007BA580(const cRZString &path);         // 0x91A1A6
void RZSplitPath_007BA580(const char *path, char *drive, char *directory, char *name, char *extension);   // 0x917BCB
extern const char *gDescriptionExtension_00B0DBEC_007BA580;

bool operator!=(const cRZString &a, const cRZString &b);   // 0x454BB0

// codegen-only: the bodies of get_path_for_description_file() (0x7B9280) and SaveDescriptionOfFile(path, description) (0x7BA300) are visible
// here because the original does not treat the path string as escaped after the second call (its destructor has no vptr store;
// plain declarations tested, 0.195). Not byte-verified in this file.
class cAlbumWithTexts_007BA580 : public cSC4WinSnapshotAlbum
{
public:
	void GetDescriptionPath_007BA580(const cRZString &path, cRZString &descriptionPath)
	{
		char drive[260], name[260], directory[260], extension[260];
		RZSplitPath_007BA580(path.c_str(), drive, directory, name, extension);
		static_cast<std::string &>(descriptionPath) = std::string(drive);
		descriptionPath.append(directory);
		descriptionPath.append(name);
		descriptionPath.append(gDescriptionExtension_00B0DBEC_007BA580);
	}
	bool SaveDescription_007BA580(const cRZString &path, const cRZString &description)
	{
		cRZString descriptionPath;
		GetDescriptionPath_007BA580(path, descriptionPath);
		if (description.size())
		{
			cRZFile file(descriptionPath);
			if (file.Open(2, 3, 1))
			{
				file.SetLength(0);
				file.SeekToPosition(0);
				file.Write(description.begin(), description.size());
				file.Close();
			}
			else
				return false;
		}
		else
			RZFileRemove_007BA580(descriptionPath);
		return true;
	}
};

#pragma code_seg(".text$007BA580")
bool cSC4WinSnapshotAlbum::SaveDescriptionOfFile()
{
	if (descriptionText != 0 && !currentFile.empty())
	{
		cRZString description;
		cRZString path(albumRoot);
		path.append(currentAlbum);
		path.append(currentFile);
		descriptionText->GetText(description);
		if (description != currentDescription)
		{
			currentDescription = description;
			static_cast<cAlbumWithTexts_007BA580 *>(this)->SaveDescription_007BA580(path, description);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
