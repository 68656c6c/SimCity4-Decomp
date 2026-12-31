#include <list>
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

class cIGZWin;
// game string with a group/instance key (0x20 bytes)
class cSLString_007BCBB0 : public cRZString
{
public:
    cSLString_007BCBB0(unsigned group, unsigned instance, bool load);   // 0x00603580
    unsigned extra[3];
};
class cISC4Album_007BCBB0 { public: virtual void vfn_0x00_007BCBB0(); virtual void vfn_0x04_007BCBB0(); virtual void vfn_0x08_007BCBB0(); virtual void vfn_0x0c_007BCBB0();
    virtual void vfn_0x10_007BCBB0(); virtual void vfn_0x14_007BCBB0(); virtual void vfn_0x18_007BCBB0(); virtual void vfn_0x1c_007BCBB0(); virtual void vfn_0x20_007BCBB0();
    virtual void vfn_0x24_007BCBB0(); virtual void vfn_0x28_007BCBB0(); virtual void vfn_0x2c_007BCBB0(); virtual unsigned GetId(); };   // +0x30
bool DeleteFileRZ_007BCBB0(const cRZString &path);   // 0x0091A1A6
void SendAlbumNotification_007BCBB0(cIGZWin *win, unsigned id, int flag);   // 0x007B62A0
void GenericNotificationDialog_007BCBB0(const cRZString &title_007BCBB0, const cRZString &text);   // 0x0078DD80
class cSC4WinSnapshotAlbum_007BCBB0
{
public:
    char pad_0x0[0xc];
    cIGZWin *mWin;            // +0x0C
    char pad_0x10[0x10];
    int mHasAlbum;            // +0x20
    cISC4Album_007BCBB0 *mAlbum;       // +0x24
    char pad_0x28[0x14];
    bool mHasPictures;        // +0x3C
    bool mDeleteEmptyAlbum;   // +0x3D
    cSLString_007BCBB0 mAlbumPath;     // +0x40
    cRZString mFolder;        // +0x60
    std::list<cRZString> mPictures;   // +0x74, remove 0x7B6EF0, size 0x411D50, clear 0x43ABA0
    cRZString mCurrent;       // +0x78
    void get_path_for_info_file_007BCBB0(const cRZString &picture, cRZString &out);          // 0x007B9140
    void get_path_for_description_file_007BCBB0(const cRZString &picture, cRZString &out);   // 0x007B9280
    bool GoToNextGraphic_007BCBB0();               // 0x007BC910
    bool RefreshGraphicList_007BCBB0(bool flag);   // 0x007BBD70
    void set_to_no_image_file_007BCBB0(bool flag); // 0x007B72D0
    bool DeleteAlbum_007BCBB0(unsigned index);     // 0x007BB5C0
    bool DeleteCurrentGraphic();
};
#pragma code_seg(".text$007BCBB0")
bool cSC4WinSnapshotAlbum_007BCBB0::DeleteCurrentGraphic()
{
    if (mHasAlbum && mCurrent.size() != 0)
    {
        cRZString current(mCurrent);
        cRZString path(mAlbumPath);
        path += mFolder;
        path += current;
        if (DeleteFileRZ_007BCBB0(path))
        {
            cRZString other;
            get_path_for_info_file_007BCBB0(path, other);
            DeleteFileRZ_007BCBB0(other);
            get_path_for_description_file_007BCBB0(path, other);
            DeleteFileRZ_007BCBB0(other);
            if (mPictures.size() > 1)
            {
                GoToNextGraphic_007BCBB0();
                mPictures.remove(current);
                RefreshGraphicList_007BCBB0(false);
                if (mPictures.size() <= 1 && mHasPictures)
                {
                    mHasPictures = false;
                    SendAlbumNotification_007BCBB0(mWin, 0x6a8cd21f, 0);
                    SendAlbumNotification_007BCBB0(mWin, 0xaa8cd25d, 0);
                }
            }
            else
            {
                mPictures.clear();
                set_to_no_image_file_007BCBB0(true);
                if (mDeleteEmptyAlbum && mAlbum)
                    DeleteAlbum_007BCBB0(mAlbum->GetId());
            }
            return true;
        }
        else
        {
            cSLString_007BCBB0 title_007BCBB0(0x6a231eaa, 0xaa56dd9d, true);
            cSLString_007BCBB0 text(0x6a231eaa, 0x4a56ddc0, true);
            GenericNotificationDialog_007BCBB0(title_007BCBB0, text);
        }
    }
    return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
