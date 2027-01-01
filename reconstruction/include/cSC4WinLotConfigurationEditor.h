#ifndef SC4_CSC4WINLOTCONFIGURATIONEDITOR_H
#define SC4_CSC4WINLOTCONFIGURATIONEDITOR_H
// cSC4WinLotConfigurationEditor (CLSID 0x4918C704): the window in which a lot is put together from buildings, props, flora, textures and fences, 0x1E8 bytes.
// Bases and virtual functions: the three class tables (0x00A8D888, 0x00A8D808 and 0x00A8D7F4) that the constructor 0x0047DA80 stores at +0, +0xD8 and +0x128.
// Names and arguments of the functions: the Mac build, unless the line says otherwise; the Mac build gives no return types. Layout: the constructor, the destructor 0x0047DC20,
// Shutdown 0x0047C510 and the functions that use the members. The names of the data members are ours.
#include <stddef.h>
#include <vector>
#include "cGZPersistResourceKey.h"
#include "cGZWinGen.h"
#include "cIGZWinGrid.h"
#include "cIGZWinMessageFilter.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "SC4Rect.h"

class cIGZFont;
class cIGZPersistDBSegment;
class cIGZPersistDBSegmentDirectoryFiles;
class cIGZWinBMP;
class cIGZWinText;
class cISC4BuildingDevelopmentSimulator;
class cISC4LotConfigurationManager;
class cISC4NetworkTool;
class cISC4PropManager;
class cSC4LotConfiguration;
class cSC4WinLotConfigurationChooser;
struct cSC4LotConfigurationObject;

// Where a lot configuration is stored, 0x2C bytes. 0x0047B1F0 and 0x0047F200 fill it in, 0x0047F050 copies it.
struct cSC4LotConfigurationIdentityInfo
{
	uint32_t lotConfigurationID;                      // +0x00, 0x0047B1F0 sets it to the instance of the key
	cGZPersistResourceKey key;                        // +0x04
	cRZString path;                                   // +0x10
	cIGZPersistDBSegment *segment;                    // +0x24
	cIGZPersistDBSegmentDirectoryFiles *directory;    // +0x28, the same segment: 0x0047B1F0 asks it for interface 0x856C8CF7
};

class cSC4WinLotConfigurationEditor : public cGZWinGen, public cIGZWinMessageFilter
{
public:
	cSC4WinLotConfigurationEditor();   // 0x0047DA80

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0047A830
	virtual uint32_t AddRef();   // 0x008AE960
	virtual uint32_t Release();   // 0x008AE970

	virtual bool DoMessage(cGZMessage &msg);   // 0x0047BA80
	virtual bool Init();   // 0x004892B0
	virtual bool Shutdown();   // 0x0047C510
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x00485710
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x00505BE0
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x00487100
	virtual bool GZOnMouseDownR(int32_t x, int32_t y, uint32_t flags);   // 0x004895A0
	virtual bool GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags);   // 0x0047AD40
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags);   // 0x00486690
	virtual ~cSC4WinLotConfigurationEditor();   // 0x0047DC20
	virtual bool SaveAs(bool, bool, bool);   // slot 152, 0x00485390
	virtual bool Close(bool, bool);   // 0x004865D0
	virtual bool WriteLotData();   // 0x0047AB70
	virtual bool CreateNewLotConfiguration();   // 0x00483B20
	virtual bool ReadLotConfigurationExemplar(const cGZPersistResourceKey &key);   // 0x00483C80
	virtual void GetDefaultPath(cRZString &path);   // 0x0047EFF0
	virtual void DoEditAreaMenu(int32_t x, int32_t y);   // 0x004871B0
	virtual void Refresh3DView();   // slot 159, 0x0047BE20

	virtual bool DoMessage(cIGZWin *win, cGZMessage &msg);   // 0x0047DD60

	static void StaticInit();   // 0x00486F20
	void LoadCursors();   // 0x0047AE20
	void PostInit();   // 0x0047B890
	void SetChooser(cSC4WinLotConfigurationChooser *newChooser);   // 0x0047AB30, the name is ours: stores the chooser window

	bool Open(const cGZPersistResourceKey &key);   // 0x00486530
	bool Save(bool showConfirmation, bool showErrors);   // 0x004852A0
	static bool GetIdentityInfoForLotConfigurationExemplarKey(const cGZPersistResourceKey &key, cSC4LotConfigurationIdentityInfo &info);   // 0x0047B1F0
	static bool GetIdentityInfoForLotConfigurationType(uint32_t type, cSC4LotConfigurationIdentityInfo &info);   // 0x0047BAD0
	static bool GetIdentityInfoForLotConfigurationExemplarPath(const cRZString &path, cSC4LotConfigurationIdentityInfo &info);   // 0x0047F200
	void SetDataHasChanged(bool changed);   // 0x00480590
	void SetTitle();   // 0x0047F0B0
	void SetLotSize(uint32_t width, uint32_t depth, bool);   // 0x00486080

	void GetLotScreenArea(cRZRect &area);   // 0x0047B390, the name is ours: the area of the lot in lotImage, in pixels
	void DrawCurrentLotConfiguration();   // 0x0047E060
	void DrawLotConfigurationObject(const cSC4LotConfigurationObject &object, cIGZBuffer *buffer);   // 0x0047CF90, the Mac build passes the object by pointer
	void TriggerLotConfigurationRedraw();   // 0x0047E870, the name is ours: draws the lot and invalidates the window and its parents
	void Prepare3DView();   // 0x0047BBA0
	void GoTo3DView();   // 0x0047B700
	void CycleLotCondition();   // 0x0047A8C0, named after its menu entry "Cycle Lot Condition": lotCondition goes from 0 to 6, then Refresh3DView

	// Functions for the current tool; the last two names are ours.
	void DoAddNewBuilding();   // 0x00483920
	void DoAddNewFlora();   // 0x004839A0
	void DoAddNewProp(bool, bool);   // 0x00483A20
	void DoAddNewLotBaseTexture();   // 0x00483AA0
	void SelectNetworkNodeTool();   // 0x0047B0A0, the name is ours: menu entry "Add New Network Node"
	void SelectFenceTool();   // 0x0047B0D0, the name is ours: menu entry "Edit Fences"

	int32_t DoHitTest(int32_t x, int32_t y, uint32_t flags, cSC4LotConfigurationObject *&object);   // 0x00483DC0
	bool DoEditMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x00486770
	bool DoEditMouseDownR(int32_t x, int32_t y, uint32_t flags);   // 0x004893E0
	bool DoEditMouseUpL(int32_t x, int32_t y, uint32_t flags);   // 0x0047A890, the name is ours: ends a drag
	bool DoEditMouseMove(int32_t x, int32_t y, uint32_t flags);   // 0x004859E0

	void SetSelectedLotConfigurationObject(cSC4LotConfigurationObject *object);   // 0x0047B100
	void CycleSelectedObject();   // 0x0047C660, replaces the selected building or flora object by the next type from the list
	void AddNewLotConfigurationObject(int32_t x, int32_t y, uint32_t flags);   // 0x00484850
	void DeleteLotConfigurationObject(cSC4LotConfigurationObject *object, bool confirm);   // 0x00480170
	void DuplicateObject(const cSC4LotConfigurationObject &object, uint32_t, uint32_t);   // 0x00484E10, the Mac build passes the object by pointer
	void RotateObject(cSC4LotConfigurationObject *object, uint32_t, uint32_t);   // 0x00484D40
	void MirrorObject(cSC4LotConfigurationObject *object, uint32_t, uint32_t);   // 0x00484DD0
	void MoveObject(cSC4LotConfigurationObject *object, uint32_t key, uint32_t modifiers);   // 0x00485040
	void MoveObject(cSC4LotConfigurationObject *object, float x, float z);   // 0x004851B0
	void MoveObjectToWithinLotBounds(cSC4LotConfigurationObject *object, bool wholeObject);   // 0x0047B480
	bool IsObjectWithinLotBounds(cSC4LotConfigurationObject *object, bool wholeObject);   // 0x0047B640
	bool VerifyObjectsAreWithinLotBounds(bool wholeObject, bool showMessage);   // 0x0047D6B0
	int32_t RemoveOutOfBoundsLotConfigurationObjects();   // 0x00484330
	uint32_t LotFoundationIsPresent();   // 0x0047B420, returns the id of the foundation or 0
	void AddLotFoundation(uint32_t foundation, bool add);   // 0x00484530
	void ToggleFence(const SC4Rect<int8_t> &fence);   // 0x0047E890
	void ToggleFence(int32_t x, int32_t y, uint32_t flags);   // 0x00484700

	void DoFenceMenu(int32_t x, int32_t y);   // 0x004805B0
	void DoOutsideAreaMenu(int32_t x, int32_t y);   // 0x00485B00
	void DoLotFoundationMenu(int32_t x, int32_t y);   // 0x00486930
	void DoLotConfigurationObjectMenu(int32_t x, int32_t y, cSC4LotConfigurationObject *object);   // 0x00487B30

	uint32_t MessageBoxA(const cRZString &message, uint32_t buttons);   // 0x0047D610
	bool DoShowHelpUI(int32_t topic);   // 0x0047CB70
	void DoSet3DViewSlopeUI();   // 0x0047DDF0
	void DoSetNetworkNodePathUI(cSC4LotConfigurationObject *object);   // 0x0047E650
	bool DoSetLotNameUI();   // 0x00480770
	bool DoSetLotSizeUI();   // 0x00486BA0
	bool DoSetRetainingWallUI();   // 0x00480910
	bool DoSetFoundationUI(uint32_t foundation, cSC4LotConfigurationObject *object);   // 0x00485D60
	bool DoSetLotCompatibilitiesUI();   // 0x00480D10
	bool DoSelectTexturesUI(std::vector<uint32_t> &chosen, std::vector<uint32_t> *current, cIGZWinGrid::SortCallback sort);   // 0x0047CC30
	bool DoSelectBuildingFamiliesUI(std::vector<uint32_t> &chosen, std::vector<uint32_t> *current);   // 0x004827D0
	bool DoSelectFloraFamiliesUI(std::vector<uint32_t> &chosen, std::vector<uint32_t> *current);   // 0x00482DC0
	bool DoSelectPropFamiliesUI(std::vector<uint32_t> &chosen, std::vector<uint32_t> *current, bool showFamilies, bool showProps);   // 0x004832E0
	bool DoSelectLotBaseTexturesUI(std::vector<uint32_t> &chosen, std::vector<uint32_t> *current);   // 0x004838C0
	void DoDialogBoxGridSort(uint32_t buttonID);   // 0x0047ABA0
	void DoDialogBoxScrollToLetter(cIGZWin *dialog, char letter);   // 0x0047CA60
	static int32_t LotTextureSort(const cIGZWinGrid::CellData *lhs, const cIGZWinGrid::CellData *rhs);   // 0x0047B050

	void GetLotConfigurationObjectName(const cSC4LotConfigurationObject &object, cRZString &name, bool capitalize);   // 0x0047F480
	void GetBuildingName(uint32_t id, cRZString &name, cISC4BuildingDevelopmentSimulator *buildings);   // 0x0047F6C0
	void GetBuildingFamilyName(uint32_t id, cRZString &name, cISC4BuildingDevelopmentSimulator *buildings);   // 0x0047F750
	void GetFloraFamilyName(uint32_t id, cRZString &name);   // 0x0047F950
	void GetPropName(uint32_t id, cRZString &name, cISC4PropManager *props);   // 0x0047FA00
	void GetPropFamilyName(uint32_t id, cRZString &name, cISC4PropManager *props);   // 0x0047FA80
	uint32_t GetFoundationNameAndImplementationType(uint32_t id, cRZString &name, cISC4BuildingDevelopmentSimulator *buildings);   // 0x0047FF30
	void GetRetainingWallName(uint32_t id, cRZString &name, cISC4BuildingDevelopmentSimulator *buildings);   // 0x00480080
	void GetAllLotBaseTextureTypes(std::vector<uint32_t> &types);   // 0x0047FC50
	static void AddPropFamilyName(const cRZString &section, const cRZString &line, void *context);   // 0x00486440
	static void AddBuildingFamilyName(const cRZString &section, const cRZString &line, void *context);   // 0x00486490
	static void AddFloraFamilyName(const cRZString &section, const cRZString &line, void *context);   // 0x004864E0

	bool dataHasChanged;                                                    // +0x12C
	cIGZFont *font;                                                         // +0x130, Init gets it from the font service 0x00913D22
	cRZAutoRefCount<cIGZUnknown> field_0x134;                               // +0x134
	cRZAutoRefCount<cIGZWinBMP> lotImage;                                   // +0x138, child 0x692352B5, in which the lot is drawn
	cRZAutoRefCount<cIGZWinText> statusText;                                // +0x13C, child 0x29235446
	cRZAutoRefCount<cIGZCursor> selectCursor;                               // +0x140, cursor 0x4A5CDC3F
	cRZAutoRefCount<cIGZCursor> buildingCursor;                             // +0x144, cursor 0x4A5CDC3A
	cRZAutoRefCount<cIGZCursor> floraCursor;                                // +0x148, cursor 0x4A5CDC3C
	cRZAutoRefCount<cIGZCursor> propCursor;                                 // +0x14C, cursor 0x4A5CDC3E
	cRZAutoRefCount<cIGZCursor> networkNodeCursor;                          // +0x150, cursor 0x4A5CDC40
	cRZAutoRefCount<cIGZCursor> textureCursor;                              // +0x154, cursor 0x4A5CDC3D
	cRZAutoRefCount<cIGZCursor> fenceCursor;                                // +0x158, cursor 0x4A5CDC3B
	cRZAutoRefCount<cSC4WinLotConfigurationChooser> chooser;                // +0x15C
	cRZAutoRefCount<cISC4LotConfigurationManager> lotConfigurationManager;  // +0x160, Init takes it from 0x00B43D18
	cSC4LotConfigurationIdentityInfo identity;                              // +0x164, where the current lot is stored
	cRZAutoRefCount<cSC4LotConfiguration> lotConfiguration;                 // +0x190
	cISC4NetworkTool *streetTool;                                           // +0x194, PostInit asks the network manager for type 3
	cISC4NetworkTool *roadTool;                                             // +0x198, PostInit asks the network manager for type 0
	int32_t currentTool;                                                    // +0x19C, 0 select, 1 building, 2 flora, 3 prop, 4 network node, 5 texture, 8 fence
	std::vector<uint32_t> selectedIDs;                                      // +0x1A0, what the next new object may be
	float unitsPerPixel;                                                    // +0x1AC
	cSC4LotConfigurationObject *selectedObject;                             // +0x1B0
	uint32_t selectedObjectIndex;                                           // +0x1B4
	bool dragging;                                                          // +0x1B8
	float dragOffsetX;                                                      // +0x1BC
	float dragOffsetZ;                                                      // +0x1C0
	std::vector<uint32_t> baseTextureTypes;                                 // +0x1C4
	std::vector<cIGZBuffer *> baseTextureBuffers;                           // +0x1D0
	uint8_t lotCondition;                                                   // +0x1DC, 0 to 6, 0x0047BE20 passes it to cISC4Lot::SetCondition
	int32_t viewSlope;                                                      // +0x1E0, degrees, of the ground in the 3D view
	uint32_t selectedBuildingType;                                          // +0x1E4, CycleSelectedObject stores the type of the building here
};

struct cSC4WinLotConfigurationEditorLayout
{
	typedef char AtDataHasChanged[offsetof(cSC4WinLotConfigurationEditor, dataHasChanged) == 0x12C ? 1 : -1];
	typedef char AtLotImage[offsetof(cSC4WinLotConfigurationEditor, lotImage) == 0x138 ? 1 : -1];
	typedef char AtChooser[offsetof(cSC4WinLotConfigurationEditor, chooser) == 0x15C ? 1 : -1];
	typedef char AtIdentity[offsetof(cSC4WinLotConfigurationEditor, identity) == 0x164 ? 1 : -1];
	typedef char AtLotConfiguration[offsetof(cSC4WinLotConfigurationEditor, lotConfiguration) == 0x190 ? 1 : -1];
	typedef char AtCurrentTool[offsetof(cSC4WinLotConfigurationEditor, currentTool) == 0x19C ? 1 : -1];
	typedef char AtSelectedObject[offsetof(cSC4WinLotConfigurationEditor, selectedObject) == 0x1B0 ? 1 : -1];
	typedef char AtBaseTextureTypes[offsetof(cSC4WinLotConfigurationEditor, baseTextureTypes) == 0x1C4 ? 1 : -1];
	typedef char AtViewSlope[offsetof(cSC4WinLotConfigurationEditor, viewSlope) == 0x1E0 ? 1 : -1];
	typedef char Size[sizeof(cSC4WinLotConfigurationEditor) == 0x1E8 ? 1 : -1];
};

#endif
