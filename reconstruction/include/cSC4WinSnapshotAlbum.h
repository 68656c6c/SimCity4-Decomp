#ifndef SC4_CSC4WINSNAPSHOTALBUM_H
#define SC4_CSC4WINSNAPSHOTALBUM_H
// cSC4WinSnapshotAlbum (0xcc bytes): the window with the pictures that the player took, one directory for each city (an album). Each picture has
// two more files with the same name, one with information about the city and one with the description that the player wrote.
// The names of the functions and their argument types are those of the Mac builds. Names of the fields are ours.
// The fields are shown by the constructor (0x007B8C70), the destructor (0x007B77B0), on_init() and on_shutdown(), and the functions named beside them.
// The pointers are counted, but plain: on_shutdown() releases those from +0x0c to +0x38, the destructor none. No function read so far releases windowGen.
#include <list>
#include <stddef.h>
#include <vector>
#include "cIGZWinProc.h"
#include "cRZString.h"

class cIGZBuffer;
class cIGZWinBtn;
class cIGZWinGen;
class cIGZWinListBox;
class cIGZWinText;
class cIGZWinTextEdit;
class cWinBMPViewGVExtra;

class cSC4WinSnapshotAlbum : public cIGZWinProc
{
public:
	cSC4WinSnapshotAlbum();   // 0x007B8C70

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x004F1F30
	virtual uint32_t AddRef();   // 0x005F47F0
	virtual uint32_t Release();   // 0x00769400
	virtual bool DoWinProcMessage(cIGZWin *window, cGZMessage &message);   // 0x0062C980, gives false
	virtual bool DoWinMsg(cIGZWin *window, uint32_t messageID, uint32_t data1, uint32_t data2, uint32_t data3);   // 0x007BDAE0
	virtual ~cSC4WinSnapshotAlbum();   // 0x007B77B0

	bool CreateSnapshotAlbumWindow(cIGZWin *&createdWindow);   // 0x007BCE40
	void DoModalWin();   // 0x007B69E0

	bool AlbumExists(const cRZString &cityName, uint32_t cityID);   // 0x007B7990
	bool CreateAlbum(const cRZString &cityName, uint32_t cityID);   // 0x007BB320
	bool DeleteAlbum(uint32_t index);   // 0x007BB5C0, always gives false
	bool GoToAlbum(uint32_t index);   // 0x007BC820
	bool GoToAlbum(const cRZString &cityName, uint32_t cityID, bool create);   // 0x007BD200
	bool GoToAlbumForCurrentCity(bool create);   // 0x007BDC90

	bool AddNewGraphic(const cRZString &sourceFile, const cRZString &information, const cRZString &description, const cRZString &cityName,
		uint32_t cityID, bool deleteSource);   // 0x007BD3D0
	bool DeleteCurrentGraphic();   // 0x007BCBB0
	bool GoToGraphic(const cRZString &file);   // 0x007BA780
	bool GoToNextGraphic();   // 0x007BC910
	bool GoToPreviousGraphic();   // 0x007BCA60
	bool SetCurrentFile(const cRZString &file, bool refresh);   // 0x007BA9D0
	bool SetInitialFile();   // 0x007BC120
	bool RefreshGraphicList(bool *changed);   // 0x007BBD70; for lists of equal length *changed is true if they are equal

	bool GetNewTempFileName(const cRZString &directory, cRZString &file);   // 0x007B7F90
	bool GetNewTempFileNameForCurrentAlbum(cRZString &path);   // 0x007BA420

	bool GetInformationOfStandardFile(const cRZString &path, cRZString &information);   // 0x007B93C0
	bool SaveInformationOfStandardFile(const cRZString &path, const cRZString &information);   // 0x007BA030
	bool GetDescriptionOfFile(const cRZString &path, cRZString &description);   // 0x007BA180
	bool SaveDescriptionOfFile(const cRZString &path, const cRZString &description);   // 0x007BA300
	bool SaveDescriptionOfFile();   // 0x007BA580, of the current picture, when the player changed it
	static bool UnObfuscateData(const cRZString &source, cRZString &result);   // 0x007B7F20, also scrambles: each character ^ 0x7b

	bool on_init(cIGZWin *window);   // 0x007BC350
	bool on_shutdown(cIGZWin *window);   // 0x007BAD30
	bool on_button_activated(cIGZWin *window, uint32_t buttonID);   // 0x007BCFC0
	bool end_dialog(cIGZWin *window, uint32_t buttonID);   // 0x007B6510

	uint32_t update_list_of_album_directories(bool &changed, bool needsPictures);   // 0x007BAEA0, gives the number of albums
	bool album_directory_has_album_entries(const cRZString &directory, bool needsPictures);   // 0x007B8FB0
	bool convert_album_directory_name_to_album_index(const cRZString &directory, uint32_t &index);   // 0x007B6CF0
	bool convert_album_directory_name_to_album_name(const cRZString &directory, cRZString &name);   // 0x007B7EA0
	void get_path_for_info_file(const cRZString &path, cRZString &infoPath);   // 0x007B9140
	void get_path_for_description_file(const cRZString &path, cRZString &descriptionPath);   // 0x007B9280
	void set_image_count_text();   // 0x007B78B0
	void set_image_count_text(uint32_t index, uint32_t count);   // 0x007B7230
	void set_to_no_image_file(bool showNoImage);   // 0x007B72D0

	uint32_t refCount;                            // +0x04
	bool initialized;                             // +0x08, between on_init() and on_shutdown()
	cIGZWin *window;                              // +0x0c
	cIGZBuffer *noImage;                          // +0x10, shown when there is no picture, set_to_no_image_file()
	cIGZBuffer *field_0x14;                       // +0x14, picture 0x2558a4cb, on_init()
	cIGZBuffer *field_0x18;                       // +0x18, picture 0x2558a4cc, DoWinMsg()
	cIGZUnknown *field_0x1c;                      // +0x1c
	cWinBMPViewGVExtra *picture;                  // +0x20, on_init() makes it
	cIGZWinListBox *albumList;                    // +0x24
	cIGZWinTextEdit *informationText;             // +0x28
	cIGZWinText *imageCountText;                  // +0x2c
	cIGZWinTextEdit *descriptionText;             // +0x30
	cIGZUnknown *field_0x34;                      // +0x34
	cIGZWinBtn *sizeButton;                       // +0x38, button 0x4a8cd356, goes back from the large window to the small one
	bool browseButtonsEnabled;                    // +0x3c, there is more than one picture, SetCurrentFile()
	bool deletesEmptyAlbum;                       // +0x3d, DeleteCurrentGraphic()
	bool field_0x3e;                              // +0x3e
	cRZString albumRoot;                          // +0x40, directory of all albums, with a backslash at the end
	std::vector<cRZString> albumDirectories;      // +0x54, each with a backslash at the end
	cRZString currentAlbum;                       // +0x60, one of them
	std::list<cRZString> images;                  // +0x74, file names of the pictures in it, RefreshGraphicList()
	cRZString currentFile;                        // +0x78, one of them
	cRZString currentPath;                        // +0x8c, its whole path
	cRZString currentDescription;                 // +0xa0, as it was read, SaveDescriptionOfFile() compares it with the text in the window
	uint32_t field_0xb4;                          // +0xb4, on_init() sets the time, or the value of the exemplar property 0x6a2f5dd3
	uint32_t field_0xb8;                          // +0xb8, 30
	std::vector<cRZString> imageExtensions;       // +0xbc, .png .jpg .jpeg .jp2 .gif .bmp
	cIGZWinGen *windowGen;                        // +0xc8, interface of the window, CreateSnapshotAlbumWindow() sets this object as its window procedure

private:
	struct CheckLayout;
};

struct cSC4WinSnapshotAlbum::CheckLayout
{
	typedef char AtWindow[offsetof(cSC4WinSnapshotAlbum, window) == 0x0c ? 1 : -1];
	typedef char AtRoot[offsetof(cSC4WinSnapshotAlbum, albumRoot) == 0x40 ? 1 : -1];
	typedef char AtImages[offsetof(cSC4WinSnapshotAlbum, images) == 0x74 ? 1 : -1];
	typedef char AtExtensions[offsetof(cSC4WinSnapshotAlbum, imageExtensions) == 0xbc ? 1 : -1];
	typedef char Size[sizeof(cSC4WinSnapshotAlbum) == 0xcc ? 1 : -1];
};

#endif
