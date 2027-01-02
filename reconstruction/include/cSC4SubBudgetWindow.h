#ifndef SC4_CSC4SUBBUDGETWINDOW_H
#define SC4_CSC4SUBBUDGETWINDOW_H
// cSC4SubBudgetWindow (SC4UI, SC4SubBudgetWindow.cpp): the window that opens from the budget window for one group of departments, for the ordinances
// or for the deals with the neighbours, and the window with the buildings of one department that opens from it. 0x140 bytes (allocated in 0x00768460).
// Class table 0x00AB5494, constructor 0x007862B0, destructor 0x0077C4C0. Names and parameter types of the functions, and the names of the records, are
// those of the Mac build; for get_window_*(), RestoreDeals() and on_shutdown() it is likely, not certain, that they belong to these addresses,
// and which of the two records for deals is NDCityList and which is NDList.
// The results come from the end of each function here. Names of fields and parameters are ours.
#include <list>
#include <vector>
#include "gzcom.h"
#include "SC4Percentage.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cIGZWinProc.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"

class cIGZWin;
class cISC4DepartmentBudget;
class cISC4NeighborDeal;
class cISCPropertyHolder;

class cSC4SubBudgetWindow : public cIGZWinProc
{
public:
	// A slider and the department whose funding it sets (0x0078BCA0).
	struct SliderInfo
	{
		uint32_t controlID;
		cRZAutoRefCount<cISC4DepartmentBudget> department;
	};
	// The funding of a department when the window opened, for RestoreStartSettings().
	struct BudgetRestoreInfo
	{
		SC4Percentage funding;
		cRZAutoRefCount<cISC4DepartmentBudget> department;
	};
	// The same for a building; the second value is the one of the equipment (0x0077BC90).
	struct IndividualRestoreInfo
	{
		IndividualRestoreInfo(cISCPropertyHolder *newBuilding, float newStaffFunding, float newEquipmentFunding);   // expanded in 0x00785740
		cRZAutoRefCount<cISCPropertyHolder> building;
		float staffFunding;
		float equipmentFunding;
	};
	// A combo box and its deal.
	struct ComboInfo
	{
		uint32_t controlID;
		int64_t value;   // +0x08, meaning not known
		cRZAutoRefCount<cISC4NeighborDeal> deal;   // +0x10
	};
	// A kind of deal that is in force with a city. That this one is NDCityList and the next one NDList is likely, not shown.
	struct NDCityList
	{
		NDCityList(uint32_t newCitySerialNumber, uint32_t newDealType) : citySerialNumber(newCitySerialNumber), dealType(newDealType) {}

		uint32_t citySerialNumber;
		uint32_t dealType;
	};
	struct NDList
	{
		uint32_t dealType;
		cRZAutoRefCount<cISC4NeighborDeal> deal;
	};
	// 0x0077E600 keeps its bytes only with this allocator; cISC4NeighborsSimulator takes the list with the default one.
	typedef std::list<cRZAutoRefCount<cISC4NeighborDeal>, cGZAllocatorServiceSTLAllocator<cRZAutoRefCount<cISC4NeighborDeal> > > DealList;
	// State of an ordinance; the name is ours.
	struct OrdinanceState
	{
		bool startOn;   // when the window opened
		bool on;        // as set in the window; 0x0078B120 passes on those that differ
	};

	cSC4SubBudgetWindow();   // 0x007862B0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x004F1F30
	virtual uint32_t AddRef();   // 0x005F47F0
	virtual uint32_t Release();   // 0x00769400
	virtual bool DoWinProcMessage(cIGZWin *pWin, cGZMessage &pMsg);   // 0x0062C980
	virtual bool DoWinMsg(cIGZWin *pWin, uint32_t dwMessageID, uint32_t data1, uint32_t data2, uint32_t data3);   // 0x0078BCA0
	virtual ~cSC4SubBudgetWindow();   // 0x0077C4C0; slot 5 is the deleting destructor 0x0077E420

	// budgetKind: 1 for the ordinances, 2 for the neighbour deals, else the id of a budget group; 0 with a departmentID.
	bool CreateSubBudgetWindow(cIGZWin *&window, uint32_t budgetKind, uint32_t periodMode, uint32_t departmentID);   // 0x00779E50
	bool DestroySubBudgetWindow();   // 0x0077A1A0
	void DoIndividualBudgetWindow(uint32_t departmentID);   // 0x00786530

	bool on_init(cIGZWin *window);   // 0x007876B0
	bool on_shutdown(cIGZWin *window);   // 0x0077E440
	bool on_button_activated(cIGZWin *window, uint32_t id);   // 0x0078B120
	void initOrdinanceBudget(cIGZWin *window);   // 0x0077C660
	void initNeighborBudget(cIGZWin *window);   // 0x0077E600
	void initIndividualBudget(cIGZWin *window);   // 0x00786690
	void updateOrdinanceBudget(cIGZWin *window);   // 0x0077ADA0
	void updateNeighborBudget(cIGZWin *window);   // 0x00781C90
	void updateIndividualBudget(cIGZWin *window, bool saveStartSettings);   // 0x00785740
	bool UpdateValues(cIGZWin *window);   // 0x007898A0
	void RestoreDeals();   // 0x0077AB40
	void RestoreStartSettings(cIGZWin *window);   // 0x0077C5E0
	bool SetOccupantFundingLevel(cISCPropertyHolder *occupant, bool equipment, float percent);   // 0x0077BC90, percent is 0 to 100

	// The frame of the window, put together from pictures; each count is a number of rows.
	void SetupWindow(cIGZWin *window, uint32_t incomeCount, uint32_t expenseCount);   // 0x0077A480
	void SetupWindowBig(cIGZWin *window, uint32_t incomeCount, uint32_t expenseCount);   // 0x0077A6F0
	void SetupWindowIndiv(cIGZWin *window, uint32_t count);   // 0x0077A960
	void SetEmptyWindow(cIGZWin *window, const cRZString &title, const cRZString &text);   // 0x0077BEC0
	int32_t GetBudgetSegment(uint32_t imageID, uint32_t x, uint32_t y, cIGZWin *parent);   // 0x0077A390, returns the height of the picture
	bool end_dialog(cIGZWin *window, uint32_t result);   // 0x00779850

	// These do not use the object.
	void add_slider(cIGZWin *parent, uint32_t id, uint32_t x, uint32_t y, uint32_t width, int32_t direction, int32_t minValue, int32_t maxValue, int32_t value);   // 0x007794E0
	void add_comboBox(cIGZWin *parent, uint32_t id, uint32_t x, uint32_t y, int32_t unused);   // 0x007798C0
	void set_comboBox(cIGZWin *parent, uint32_t id, uint32_t dealType, cISC4NeighborDeal *deal, uint32_t format, int32_t mode, ComboInfo &info);   // 0x0077DAB0
	int32_t add_text(cIGZWin *parent, uint32_t id, int32_t x, int32_t y, const cIGZString &text, uint32_t alignment, uint32_t font, uint8_t red, uint8_t green, uint8_t blue);   // 0x00779660, returns the width
	int32_t add_fixed_text(cIGZWin *parent, uint32_t id, int32_t x, int32_t y, int32_t width, const cRZString &text, uint32_t alignment, uint32_t font, uint8_t red, uint8_t green, uint8_t blue);   // 0x00779B80, returns width
	int32_t add_text_button(cIGZWin *parent, uint32_t id, int32_t x, int32_t y, int32_t width, const cRZString &text, int32_t captionStyle, uint32_t font, uint8_t red, uint8_t green, uint8_t blue);   // 0x00779CA0, returns width; captionStyle is a cIGZWinBtn::tCapStyle in the Mac build
	void add_image_button1(cIGZWin *parent, uint32_t id, int32_t x, int32_t y, uint32_t imageID, char unused, bool checked);   // 0x0077B7B0
	void add_image_button2(cIGZWin *parent, uint32_t id, int32_t x, int32_t y, uint32_t imageID, char unused, bool withCaption);   // 0x0077B960
	void add_Bitmap(uint32_t imageID, uint32_t x, uint32_t y, cIGZWin *parent, uint32_t id);   // 0x0077A250
	// A control keeps what it stands for as its parameter 0x4bfee088. The Mac build has four functions; here
	// the two that set share one address, and the two that get (likely) share the other.
	void set_window_department(cIGZWin *window, uint32_t id, cISC4DepartmentBudget *department);   // 0x007795A0
	cISC4DepartmentBudget *get_window_department(cIGZWin *window, uint32_t id);   // 0x00779600
	void set_window_indiv_item(cIGZWin *window, uint32_t id, cISCPropertyHolder *item);   // 0x007795A0
	cISCPropertyHolder *get_window_indiv_item(cIGZWin *window, uint32_t id);   // 0x00779600

	uint32_t mRefCount;
	bool mInitialized;   // +0x08, from on_init() to on_shutdown()
	cRZAutoRefCount<cIGZWin> mWindow;          // +0x0c
	cRZAutoRefCount<cIGZWin> mContentWindow;   // +0x10, with the frame, the texts and the totals
	cRZAutoRefCount<cIGZWin> mInfoWindow;      // +0x14, a text over the rest: an ordinance (0x0078B120) or that there is nothing to show (0x0077BEC0)
	cRZAutoRefCount<cIGZWin> mInfoTextWindow;  // +0x18, inside mInfoWindow
	cRZAutoRefCount<cSC4SubBudgetWindow> mIndividualWindow;   // +0x1c
	uint32_t mBudgetKind;      // +0x20
	uint32_t mDepartmentID;    // +0x24, 0 unless the window shows the buildings of a department
	int32_t mPeriodMode;       // +0x28, 0: amounts for a month, 1: for a year
	std::vector<SliderInfo> mSliders;                       // +0x2c
	std::vector<BudgetRestoreInfo> mStartFundings;          // +0x38
	std::vector<IndividualRestoreInfo> mStartIndividual;    // +0x44
	std::vector<ComboInfo> mCombos;                         // +0x50
	std::vector<NDCityList> mActiveDeals;                   // +0x5c
	std::vector<NDList> mDeals;                             // +0x68
	std::vector<uint32_t> mRowOrdinances;                   // +0x74, for each row the index in mOrdinanceIDs
	int32_t mHeight;          // +0x80
	int32_t mWidth;           // +0x84
	int32_t mRowHeight;        // +0x88
	int64_t mTotal;            // +0x90
	int32_t mIncomeY;          // +0x98, where the next row goes
	int32_t mExpenseY;         // +0x9c
	uint32_t mOrdinanceCount;  // +0xa0
	uint32_t *mOrdinanceIDs;   // +0xa4, mOrdinanceCount of them
	OrdinanceState *mOrdinanceStates;   // +0xa8, likewise
	int64_t mPeriodFactor;     // +0xb0, 1 or 12 months (0x007876B0)
	cRZString mIncomeLabel;        // +0xb8
	cRZString mIncomeValueLabel;   // +0xcc
	cRZString mExpenseLabel;       // +0xe0
	cRZString mExpenseValueLabel;  // +0xf4
	cRZString mTotalLabel;         // +0x108
	uint32_t mIncomeScroll;    // +0x11c, the first row shown
	uint32_t mExpenseScroll;   // +0x120
	uint32_t mIncomeRows;      // +0x124
	uint32_t mExpenseRows;     // +0x128; the number of buildings in 0x00786690
	bool mUpdating;            // +0x12c, inside UpdateValues()
	DealList mDealList;        // +0x130
	uint32_t mPurpose;         // +0x134, which budget items of the buildings are shown
	uint32_t mPurpose2;        // +0x138, a second one for schools and hospitals, else 0 (0x00786690)
};

#endif
