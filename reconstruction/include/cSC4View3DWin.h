#ifndef SC4_CSC4VIEW3DWIN_H
#define SC4_CSC4VIEW3DWIN_H
// cSC4View3DWin: the window that shows the city, 0x448 bytes. Bases and virtual functions: the four class tables (0x00ABCE40, 0x00ABCE2C,
// 0x00ABCE1C and 0x00ABCBC0) that the constructor (0x007F0A70) stores at +0, +4, +8 and +0xC. Names and arguments of the functions: the Mac build, unless the line says otherwise;
// only the functions that a source here defines or calls are declared beside the virtual ones. Layout: the constructor and the sources of
// the functions. The names of the members are ours, after the functions that use them.
#include <stddef.h>
#include <list>
#include <map>
#include <vector>
#include "cGZWin.h"
#include "cIGZMessage2.h"
#include "cIGZMessageTarget2.h"
#include "cIGZWinMessageFilter.h"
#include "cISC4View3DWin.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZTimer.h"
#include "SC4Point.h"

class cGZMessage;
class cIGZBuffer;
class cIGZGimexFactory;
class cIGZPersistDBSegment;
class cIGZWinBMP;
class cIGZWinGen;
class cIGZWinProc;
class cIGZWinText;
class cISC4AutomataManager;
class cISC4CatalogItem;
class cISC4OccupantFilter;
class cISC4Simulator;
class cISC4WinCatalogView;
class cRZCmdLine;
class cSC4CameraControl;
class cSC4ProgressScreen;

// What 0x007E57C0 and 0x007E57E0 fill in.
class cSC4ViewFilterInformation { public: cISC4OccupantFilter *filter; };
class cSC4ViewLevelInformation { public: uint32_t level; };

class cSC4View3DWin : public cISC4View3DWin, public cIGZMessageTarget2, public cIGZWinMessageFilter, public cGZWin
{
public:
	// How far a catalog is scrolled and which item, an id, is selected in it; the constructor sets the selection.
	struct CatalogState { int32_t scroll; uint32_t selection; };
	// One text at the cursor; the list keeps the one with the highest priority first (0x007F5CF0).
	struct CursorText
	{
		uint32_t id;
		uint32_t priority;
		cRZString title;
		cRZString body;
		uint32_t icon;
		CursorText() {}
		CursorText(const CursorText &other);   // 0x007EFE60
	};

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x007E5630
	virtual uint32_t AddRef();   // 0x007E56D0
	virtual uint32_t Release();   // 0x007E56E0

	virtual cIGZWin *AsIGZWin();   // 0x005F8400
	virtual cISC43DRender *GetRenderer();   // 0x0043FD00
	virtual cIGZUnknown *GetModelMaker();   // 0x007F0FE0
	virtual cISC4ViewManager *GetViewManager();   // 0x007E60B0
	virtual bool ProcessCommand(uint32_t dwCommandID, cIGZCommandParameterSet &, cIGZCommandParameterSet &);   // 0x007F1C10
	virtual bool SetZoom(int32_t nZoomLevel);   // 0x007E60E0
	virtual bool ZoomIn();   // 0x007E62C0
	virtual bool ZoomOut();   // 0x007E6320
	virtual bool SetZoomLimits(int32_t nLower, int32_t nUpper);   // 0x007E6150
	virtual bool CanZoomIn();   // 0x007E5780
	virtual bool CanZoomOut();   // 0x007E57A0
	virtual bool SetRotation(int32_t nOrientation);   // 0x007E61D0
	virtual bool RotateLeft();   // 0x007E6220
	virtual bool RotateRight();   // 0x007E6270
	virtual bool SetZoomAndRotation(int32_t nZoom, int32_t nRotation);   // 0x007E6380
	virtual bool GetCurrentViewFilterInfo(cSC4ViewFilterInformation &sInfo);   // 0x007E57C0
	virtual bool SetCurrentViewFilterInfo(cSC4ViewFilterInformation &sInfo);   // 0x007E63F0
	virtual void GetCurrentViewLevelInfo(cSC4ViewLevelInformation &sInfo);   // 0x007E57E0
	virtual bool SetCurrentViewLevelInfo(cSC4ViewLevelInformation &sInfo);   // 0x007E6500
	virtual int32_t GetCurrentViewLevel();   // 0x007E57F0
	virtual bool SetCurrentViewLevel(uint32_t nLevel);   // 0x007E5800
	virtual cISC4ViewInputControl *GetCurrentViewInputControl();   // 0x007E65E0
	virtual bool SetCurrentViewInputControl(cISC4ViewInputControl *pControl, int32_t sOperation);   // 0x007EBD70
	virtual bool RemoveCurrentViewInputControl(bool suppressPreviousControlRestore);   // 0x007E9390
	virtual bool RemoveAllViewInputControls(bool suppressPreviousControlRestore);   // 0x007E5820
	virtual bool AddPersistentViewInputControl(cISC4ViewInputControl *pControl);   // 0x007EBEA0
	virtual bool RemovePersistentViewInputControl(cISC4ViewInputControl *pControl);   // 0x007E7FB0
	virtual bool RemoveAllPersistentViewInputControls();   // 0x007E8030
	virtual cIGZWinKeyAccelerator *GetKeyAccelerator();   // 0x007E56F0
	virtual bool SetKeyAccelerator(cIGZWinKeyAccelerator *pAccelerator);   // 0x007E5700
	virtual void SetScrolling(bool bScrolling, float angle, float speed);   // 0x007F64F0
	virtual bool ScrollStop();   // 0x007E5740
	virtual bool KillKeyboardScrolling();   // 0x007E7F90
	virtual bool PickTerrain(int32_t screenX, int32_t screenZ, float *pWorldCoordsOut, bool bUnknownFlag);   // 0x007E5840
	virtual bool PickOccupant(int32_t screenX, int32_t screenZ, cISC4Occupant *&pOccupantOut);   // 0x007E5890
	virtual void DisplayTerrainPickDebugString(int32_t, int32_t);   // 0x006F7DC0
	virtual bool GetTerrainQueryEnabled();   // 0x007E5900
	virtual void SetCursorText(uint32_t cursorId, uint32_t priority, const cIGZString *title, const cIGZString *body, int32_t icon);   // 0x007F5CF0
	virtual void ClearCursorText(uint32_t cursorId);   // 0x007EF7A0
	virtual bool SetCostIndicator(uint32_t);   // 0x007F0FF0
	virtual bool SetCostIndicator(uint32_t, uint32_t);   // 0x007EC800
	virtual bool ClearCostIndicator(bool);   // 0x007EC900
	virtual void SetErrorReportString(const char *);   // 0x00648F10
	virtual uint8_t GetGlobalEffectTriggerState(uint32_t);   // 0x007EB850
	virtual int32_t AssertGlobalEffectTrigger(uint32_t);   // 0x007ECCE0
	virtual int32_t RetractGlobalEffectTrigger(uint32_t);   // 0x007EB8A0
	virtual int32_t GetCoverageHelper();   // 0x007F1010
	virtual bool SetCursorTextPosition3D(const cS3DVector3 &);   // 0x007E90F0
	virtual uint32_t GetLastSelectedBuilding();   // 0x007F1060
	virtual uint32_t GetLastSelectedLot();   // 0x007F1080
	virtual void SetLastSelectedBuilding(uint32_t);   // 0x007F1020
	virtual void SetLastSelectedLot(uint32_t);   // 0x007F1040
	virtual bool MinimizeUI(bool);   // 0x007E91E0
	virtual void ShowMissionStatusPanel(uint32_t);   // 0x007ECF60
	virtual bool HideMissionStatusPanel();   // 0x007E77F0
	virtual bool UpdateMissionStatusPanel();   // 0x007EB970
	virtual bool CloseSecondaryMenu();   // 0x007E5D20
	virtual void CloseTertiaryMenu();   // 0x007E5E90

	virtual bool DoMessage(cIGZMessage2 *pMessage);   // 0x007F53C0
	virtual bool DoMessage(cIGZWin *win, cGZMessage &msg);   // 0x007F58E0

	virtual bool DoMessage(cGZMessage &msg);   // 0x007F3E50
	virtual bool Init();   // 0x007E9900
	virtual bool Shutdown();   // 0x007F1320
	virtual bool GZPaint();   // 0x007F6200
	virtual bool GZOnCharacter(uint8_t character);   // 0x007E6600
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x0062C980
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x0062C980
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x007E68D0
	virtual bool GZOnMouseDownR(int32_t x, int32_t y, uint32_t flags);   // 0x007E6A00
	virtual bool GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags);   // 0x007E8170
	virtual bool GZOnMouseUpR(int32_t x, int32_t y, uint32_t flags);   // 0x007E82E0
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags);   // 0x007E9460
	virtual bool GZOnMouseWheel(int32_t x, int32_t y, uint32_t flags, int32_t delta);   // 0x007E6B50
	virtual bool GZOnMouseExit(cIGZWin *next);   // 0x007E96E0
	virtual bool GZOnCommand(uint32_t command, uint32_t data);   // 0x007E5BA0
	virtual ~cSC4View3DWin();

	cSC4View3DWin();   // 0x007F0A70
	bool IsItemActive(uint32_t type, uint32_t instance);   // 0x007E5960, the name is ours
	void UpdateSpeedButtons();   // 0x007E59B0
	void UpdateZoomButtons();   // 0x007E5B00
	void DoTemporarySimHiddenPause();   // 0x007E5B40
	void CreateProgressScreen(bool);   // 0x007E5BB0
	void InvokeSecondaryMenu(uint32_t scriptID, uint32_t menuID, cIGZWin *parent, uint32_t buttonID);   // 0x007E5C10
	bool ToggleContourDisplay();   // 0x007E5FB0
	bool ProcessKeyDown(uint32_t key, uint32_t modifiers);   // 0x007E66D0, the name is not certain
	bool ProcessKeyUp(uint32_t key, uint32_t modifiers);   // 0x007E67D0, the name is not certain
	void RecalcScrollVelocity();   // 0x007E6C60
	void InvokeZoningTool(uint32_t zoneType);   // 0x007E6DA0
	void DoBudgetFailure();   // 0x007E6E00
	void UpdateAmbientLightLevel();   // 0x007E6E40
	void UpdateDayNightButtons();   // 0x007E6EE0
	void DoDayNightMenu(uint32_t menuID);   // 0x007E70C0
	void SetCostIndicatorAlpha(uint8_t alpha);   // 0x007E7220, passes it on next to three 0xff colour parts
	void RunGlobalTerrainTool(int32_t);   // 0x007E75B0
	void HandleAdviceLinkMessage(cGZMessage &msg);   // 0x007E7830
	void SendViewInputControlChangeMessage(cISC4ViewInputControl *oldControl, cISC4ViewInputControl *newControl);   // 0x007E8090
	void UpdateMayorRatingBar();   // 0x007E8510
	void UpdateAlertBorder();   // 0x007E8A90
	void ShowPanel(uint32_t);   // 0x007E8B90
	void HidePanel(uint32_t);   // 0x007E8CA0
	void CursorTextChanged();   // 0x007E8E40, the name is not certain
	void UpdateCostIndicator(float seconds);   // 0x007E8F30
	void UpdateCursorTextPositions(int32_t x, int32_t z);   // 0x007E9090
	void ObliterateCity();   // 0x007E9150
	void DoPreCityShutdown();   // 0x007E9780, the name is ours
	void DoCityObliterated();   // 0x007E97A0
	void InvokeDisaster(uint32_t);   // 0x007E9DB0
	void InvokeCatalogItemCommand(uint32_t type, uint32_t instance, bool);   // 0x007E9FA0
	void DoSave(cIGZPersistDBSegment *segment);   // 0x007EA5B0
	void UpdateSimulationClock();   // 0x007EA6E0
	void Update24HourClockHover();   // 0x007EA810
	void UpdateBudget();   // 0x007EA970
	void UpdatePopulation();   // 0x007EAAA0
	void UpdateCityName();   // 0x007EAB60
	void RenderCostIndicator();   // 0x007EAC70
	void InvokeTertiaryMenu(uint32_t menuID, cIGZWin *parent, uint32_t buttonID, cISC4WinCatalogView *menu, uint32_t frameImageID, CatalogState *state);   // 0x007EAEB0
	bool DoEstablishCityDialog();   // 0x007EB320
	void UpdateMissionProgress(cIGZUnknown *, uint32_t);   // 0x007EBB20
	void DoCityEstablished();   // 0x007EBF30
	void DoLoad(cIGZPersistDBSegment *segment);   // 0x007EBFA0; the Mac build has a second argument, cIGZVariant *, this one pops 4 bytes
	void Update24HourClock(uint32_t time, uint32_t);   // 0x007EC0B0
	void DoPanelCommandGUI(uint32_t command);   // 0x007EC2D0
	void DoFloraCatalogView(cIGZWin *parent, uint32_t, uint32_t, uint32_t, CatalogState *state);   // 0x007EC680
	void DoZoneCatalogView(cIGZWin *parent, uint32_t, uint32_t, uint32_t, CatalogState *state);   // 0x007EC6E0
	void DoZoningMenu(cIGZWin *win, cGZMessage &msg);   // 0x007EC740
	void AddAutomataToItemList(cISC4AutomataManager *manager, std::multimap<int32_t, cISC4CatalogItem *> &items);   // 0x007EC980
	bool SetRenderProperties(const cIGZString &name, const cIGZString &value);   // 0x007ECDA0
	void DoPostCityInit();   // 0x007ED0F0
	void DoLandscapeMenu(cIGZWin *win, cGZMessage &msg);   // 0x007ED720
	void AddGUI();   // 0x007EDEB0
	void RemoveGUI();   // 0x007EF200
	void ReadTunableValues();   // 0x007EF820
	void AddWinAnimationRecorder(bool);   // 0x007F0840
	bool AddBackgroundImageToRenderer();   // 0x007F1640
	bool ProcessCheatCode(uint32_t cheat, cRZCmdLine &arguments);   // 0x007F3510
	void DoPreCityInit();   // 0x007F41B0
	void HandleButtonActivated(cIGZWin *win, cGZMessage &msg);   // 0x007F4690
	void DoScrollEnd();   // 0x007F6160
	void DoScrollBegin();   // 0x007F6410

	char unknown_0xE4[0xC];                                      // +0xE4, two flags at +0xE4 and +0xE5
	cSC4CameraControl *cameraControl;                            // +0xF0
	cISC43DRender *renderer;                                     // +0xF4, 0x0043FD00 returns it
	cIGZUnknown *modelMaker;                                     // +0xF8
	char unknown_0xFC[4];                                        // +0xFC
	cRZTimer timer_0x100;                                        // +0x100
	bool flag_0x118;                                             // +0x118, set by message 0x13 and cleared by 0x14 (0x007F3E50)
	uint32_t mouseModifiers;                                     // +0x11C
	cIGZWinKeyAccelerator *viewKeyAccelerator;                   // +0x120
	bool flag_0x124;                                             // +0x124
	bool flag_0x125;                                             // +0x125
	bool terrainQueryEnabled;                                    // +0x126
	bool flag_0x127;                                             // +0x127
	char unknown_0x128[0xC];                                     // +0x128, a set of message types, filled from 0x00ABC070 by the constructor
	std::vector<cISC4ViewInputControl *> inputControls;          // +0x134, the current one is the last
	std::vector<cISC4ViewInputControl *> persistentInputControls; // +0x140
	std::list<cRZAutoRefCount<cIGZMessage2> > pendingMessages;   // +0x14C, queued by DoMessage (0x007F53C0)
	cIGZGimexFactory *gimexFactory;                              // +0x150
	cISC4Simulator *simulator;                                   // +0x154
	int32_t backgroundKind;                                      // +0x158, 0 not known yet, 1 Background2D, 2 Background3D (0x007F1640)
	bool flag_0x15C;                                             // +0x15C
	cRZTimer hiddenPauseTimer;                                   // +0x160
	bool hiddenPauseActive;                                      // +0x178
	char unknown_0x179[0x13];                                    // +0x179, an int32_t at +0x17C starts as 2000
	cIGZWin *mainWindow;                                         // +0x18C
	cIGZWinGen *mainWindowGen;                                   // +0x190
	cIGZWin *viewButton;                                         // +0x194
	std::vector<cRZAutoRefCount<cIGZWin> > windows;              // +0x198
	std::vector<cIGZWin *> menuWindows[5];                       // +0x1A4
	cIGZWinGen *menuWindowGens[5];                               // +0x1E0
	int32_t openPanel;                                           // +0x1F4, 0 to 4, -1 for none (0x007EC2D0)
	cIGZWin *secondaryMenuWindow;                                // +0x1F8
	cIGZWin *tertiaryMenuWindow;                                 // +0x1FC
	uint32_t secondaryMenuID;                                    // +0x200
	uint32_t tertiaryMenuID;                                     // +0x204
	CatalogState *tertiaryMenuState;                             // +0x208
	CatalogState catalogStates[25];                              // +0x20C, selections set by the constructor
	bool flag_0x2D4;                                             // +0x2D4, cleared when panel 1 is hidden (0x007E8CA0), the next two with panels 2 and 4
	bool flag_0x2D5;                                             // +0x2D5
	bool flag_0x2D6;                                             // +0x2D6
	cIGZWinProc *emptyWinProc;                                   // +0x2D8
	cIGZWinProc *mainMenuWinProc;                                // +0x2DC
	char unknown_0x2E0[4];                                       // +0x2E0
	cIGZWinProc *mySimWinProc;                                   // +0x2E4, a cSC4MySimWinProc: 0x007EDEB0 calls its Init (0x0076E9F0)
	cIGZUnknown *field_0x2E8;                                    // +0x2E8
	char unknown_0x2EC[0xC];                                     // +0x2EC, two floats
	cRZAutoRefCount<cIGZWinProc> winProc_0x2F8;                  // +0x2F8, a cSC4GraphsViewWinProc: 0x007E8CA0 calls its IsVisible (0x0076B6A0)
	cRZAutoRefCount<cIGZWinProc> winProc_0x2FC;                  // +0x2FC
	cRZAutoRefCount<cIGZWin> panel_0x300;                        // +0x300
	cRZAutoRefCount<cIGZWin> panel_0x304;                        // +0x304
	cRZAutoRefCount<cIGZWin> panel_0x308;                        // +0x308
	cRZAutoRefCount<cIGZWin> panel_0x30C;                        // +0x30C
	cIGZWinText *clockText;                                      // +0x310
	cIGZWinText *text_0x314;                                     // +0x314
	cIGZWinText *text_0x318;                                     // +0x318
	cIGZUnknown *field_0x31C;                                    // +0x31C
	cISC4OccupantFilter *viewFilter;                             // +0x320
	uint32_t currentViewLevel;                                   // +0x324
	float scrollAngle;                                           // +0x328
	float scrollSpeed;                                           // +0x32C
	bool scrolling;                                              // +0x330
	float field_0x334;                                           // +0x334
	bool flag_0x338;                                             // +0x338
	bool flag_0x339;                                             // +0x339
	char unknown_0x33A[6];                                       // +0x33A
	float field_0x340;                                           // +0x340
	float field_0x344;                                           // +0x344
	int32_t keyScrollX;                                          // +0x348
	int32_t keyScrollZ;                                          // +0x34C
	int32_t edgeScrollX;                                         // +0x350
	int32_t edgeScrollZ;                                         // +0x354
	int32_t mouseDownX;                                          // +0x358
	int32_t mouseDownZ;                                          // +0x35C
	bool mouseMoved;                                             // +0x360
	int32_t minZoom;                                             // +0x364
	int32_t maxZoom;                                             // +0x368
	char unknown_0x36C[0x44];                                    // +0x36C, an object built by 0x007E3650 from +0x380 to +0x3AF
	uint32_t costIndicatorAmount;                                // +0x3B0, the money that 0x007EAC70 writes
	int32_t costIndicatorState;                                  // +0x3B4
	int32_t field_0x3B8;                                         // +0x3B8
	float costIndicatorFadeTime;                                 // +0x3BC, milliseconds left
	SC4Point<int32_t> costIndicatorPosition;                     // +0x3C0
	SC4Point<int32_t> costIndicatorFadeStart;                    // +0x3C8
	cRZAutoRefCount<cIGZBuffer> costIndicatorImage;              // +0x3D0
	cRZAutoRefCount<cIGZWinBMP> costIndicatorWindow;             // +0x3D4
	cRZAutoRefCount<cIGZUnknown> cursorTextWindow;               // +0x3D8
	std::list<CursorText> cursorTexts;                           // +0x3DC, the highest priority first
	cRZAutoRefCount<cIGZBuffer> buffer_0x3E0;                    // +0x3E0
	char coverageHelper[0x18];                                   // +0x3E4, built by 0x007D26F0; 0x007F1010 returns its address
	bool contourDisplay;                                         // +0x3FC
	int32_t contourDisplayHandle;                                // +0x400, -1 while the contours are off
	cSC4ProgressScreen *progressScreen;                          // +0x404
	bool flag_0x408;                                             // +0x408
	cRZAutoRefCount<cIGZWin> missionStatusPanel;                 // +0x40C
	char unknown_0x410[0x2C];                                    // +0x410, a cRZString at +0x414 and a hash_map behind it
	uint32_t lastSelectedBuilding;                               // +0x43C
	uint32_t lastSelectedLot;                                    // +0x440
	bool hasLastSelectedBuilding;                                // +0x444
	bool hasLastSelectedLot;                                     // +0x445
	bool flag_0x446;                                             // +0x446
};

struct cSC4View3DWinLayout
{
	typedef char AtCameraControl[offsetof(cSC4View3DWin, cameraControl) == 0xF0 ? 1 : -1];
	typedef char AtTimer_0x100[offsetof(cSC4View3DWin, timer_0x100) == 0x100 ? 1 : -1];
	typedef char AtTerrainQueryEnabled[offsetof(cSC4View3DWin, terrainQueryEnabled) == 0x126 ? 1 : -1];
	typedef char AtInputControls[offsetof(cSC4View3DWin, inputControls) == 0x134 ? 1 : -1];
	typedef char AtGimexFactory[offsetof(cSC4View3DWin, gimexFactory) == 0x150 ? 1 : -1];
	typedef char AtHiddenPauseTimer[offsetof(cSC4View3DWin, hiddenPauseTimer) == 0x160 ? 1 : -1];
	typedef char AtMainWindow[offsetof(cSC4View3DWin, mainWindow) == 0x18C ? 1 : -1];
	typedef char AtMenuWindowGens[offsetof(cSC4View3DWin, menuWindowGens) == 0x1E0 ? 1 : -1];
	typedef char AtCatalogStates[offsetof(cSC4View3DWin, catalogStates) == 0x20C ? 1 : -1];
	typedef char AtEmptyWinProc[offsetof(cSC4View3DWin, emptyWinProc) == 0x2D8 ? 1 : -1];
	typedef char AtWinProc_0x2F8[offsetof(cSC4View3DWin, winProc_0x2F8) == 0x2F8 ? 1 : -1];
	typedef char AtViewFilter[offsetof(cSC4View3DWin, viewFilter) == 0x320 ? 1 : -1];
	typedef char AtKeyScrollX[offsetof(cSC4View3DWin, keyScrollX) == 0x348 ? 1 : -1];
	typedef char AtCostIndicatorState[offsetof(cSC4View3DWin, costIndicatorState) == 0x3B4 ? 1 : -1];
	typedef char AtCursorTexts[offsetof(cSC4View3DWin, cursorTexts) == 0x3DC ? 1 : -1];
	typedef char AtContourDisplay[offsetof(cSC4View3DWin, contourDisplay) == 0x3FC ? 1 : -1];
	typedef char AtProgressScreen[offsetof(cSC4View3DWin, progressScreen) == 0x404 ? 1 : -1];
	typedef char AtMissionStatusPanel[offsetof(cSC4View3DWin, missionStatusPanel) == 0x40C ? 1 : -1];
	typedef char AtLastSelectedBuilding[offsetof(cSC4View3DWin, lastSelectedBuilding) == 0x43C ? 1 : -1];
	typedef char Size[sizeof(cSC4View3DWin) == 0x448 ? 1 : -1];
};

#endif
