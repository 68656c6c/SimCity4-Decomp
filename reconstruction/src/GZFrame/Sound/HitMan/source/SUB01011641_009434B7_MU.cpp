// flags: o1
// vector<smart pointer>::_M_allocate_and_copy, written out: memory for count pointers, then the copies.
class cIUnknown_009434B7_009434B7
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
};

// smart pointer; a copy adds a reference
struct tRef_009434B7_009434B7
{
	cIUnknown_009434B7_009434B7 *object;
};

// STLport's __false_type: selects the copy with constructors
struct tFalseType_009434B7
{
	tFalseType_009434B7() {}
};

void *Allocate_0090CF54_009434B7(unsigned int size);   // 0x0090CF54
tRef_009434B7_009434B7 *CopyRefs_00943489_009434B7(const tRef_009434B7_009434B7 *first, const tRef_009434B7_009434B7 *last, tRef_009434B7_009434B7 *result, const tFalseType_009434B7 &);   // 0x00943489

struct tRefVector_009434B7_009434B7
{
	tRef_009434B7_009434B7 *first;
	tRef_009434B7_009434B7 *last;
	tRef_009434B7_009434B7 *endOfStorage;

	tRef_009434B7_009434B7 *AllocateAndCopy(unsigned int count, const tRef_009434B7_009434B7 *from, const tRef_009434B7_009434B7 *to);
};

#pragma code_seg(".text$009434B7")
tRef_009434B7_009434B7 *tRefVector_009434B7_009434B7::AllocateAndCopy(unsigned int count, const tRef_009434B7_009434B7 *from, const tRef_009434B7_009434B7 *to)
{
	tRef_009434B7_009434B7 *result = count ? static_cast<tRef_009434B7_009434B7 *>(Allocate_0090CF54_009434B7(count * sizeof(tRef_009434B7_009434B7))) : 0;
	CopyRefs_00943489_009434B7(from, to, result, tFalseType_009434B7());
	return result;
}
#pragma code_seg()
