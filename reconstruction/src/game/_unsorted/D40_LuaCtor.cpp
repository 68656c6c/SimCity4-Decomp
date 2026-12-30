#include <string>
#include "cRZString.h"
#include <vector>
#include <list>
#include <hash_map>

class cRZUnknown_008B6480
{
public:
	cRZUnknown_008B6480();   // 0x0090DA1E
	virtual void UnknownMethod();

private:
	int refCount;
};

class cInterfaceA_008B6480
{
public:
	virtual void MethodA();
};

class cInterfaceB_008B6480
{
public:
	virtual void MethodB();
};

class cRecordList_008B6480   // vector of 44-byte records
{
public:
	cRecordList_008B6480(unsigned int count);   // 0x008B62A0

private:
	void *first, *last, *end;
};

struct tFreeList_008B6480
{
	tFreeList_008B6480() : head(0) {}
	void *head;
};

class cSCLuaClass2BD13FB4_008B6480 : public cRZUnknown_008B6480, public cInterfaceA_008B6480, public cInterfaceB_008B6480
{
public:
	cSCLuaClass2BD13FB4_008B6480();
	virtual void UnknownMethod();
	virtual void MethodA();
	virtual void MethodB();

private:
	tFreeList_008B6480 freeRecords;            // +0x10
	cRecordList_008B6480 records;              // +0x14
	std::list<int> items;               // +0x20
	std::hash_map<long, long> lookup;   // +0x24
	std::vector<int> references;        // +0x38
	cRZString name;                   // +0x44
};

#pragma code_seg(".text$008B6480")
cSCLuaClass2BD13FB4_008B6480::cSCLuaClass2BD13FB4_008B6480()
	: records(500)
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
