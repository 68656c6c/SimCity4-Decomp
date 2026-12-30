// flags: o1
// __uninitialized_copy of smart pointers (copy, then AddRef through vtable slot 1), written out as a plain loop
class cIUnknown_00943489
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
};

// smart pointer; a copy adds a reference
struct tRef_00943489
{
	cIUnknown_00943489 *object;
};

#pragma code_seg(".text$00943489")
tRef_00943489 *CopyRefs_00943489(tRef_00943489 *first, tRef_00943489 *last, tRef_00943489 *result)
{
	tRef_00943489 *current = result;
	for (; first != last; ++first, ++current)
	{
		if (current)
		{
			current->object = first->object;
			if (current->object)
				current->object->AddRef();
		}
	}
	return current;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
