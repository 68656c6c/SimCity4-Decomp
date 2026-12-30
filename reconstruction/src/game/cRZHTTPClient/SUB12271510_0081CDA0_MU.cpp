//@@block 0081CDA0
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"

const char *HTTPMethodName_0081CDA0(int method);	// 0x817D00

struct tHTTPHeader_0081CDA0 { std::string name, value; };	// copied by 0x818400

class cHTTPMessage_0081CDA0
{
public:
	cHTTPMessage_0081CDA0();	// 0x81A910
	virtual ~cHTTPMessage_0081CDA0();
	uint32_t AddRef() { return ++mRefCount; }
	uint32_t Release()	// 0x817790
	{
		if (mRefCount > 1)
			return --mRefCount;
		delete this;
		return 0;
	}

	uint32_t mRefCount;	// 0x04
	cRZString mMethod;	// 0x08
	cRZString mURL;	// 0x1c
	cRZString field_0x30;
	int field_0x44;
	int field_0x48;
	std::string field_0x4c;
	std::vector<tHTTPHeader_0081CDA0> mHeaders;	// 0x58
	bool field_0x64;
	std::string mBody;	// 0x68
	int field_0x74;
};

class cRZHTTPClient_0081CDA0
{
public:
	enum { kPost = 5 };
	int Send_0081CDA0(cHTTPMessage_0081CDA0 *message, int timeout);	// 0x81CA90
	int Request(int method, const cRZString &url, const cRZString *body, bool bodyFlag, const tHTTPHeader_0081CDA0 *headers,
		uint32_t headerCount, int timeout);
};

// Builds a message and sends it; returns the id of the request, 0 if there is none.
#pragma code_seg(".text$0081CDA0")
int cRZHTTPClient_0081CDA0::Request(int method, const cRZString &url, const cRZString *body, bool bodyFlag, const tHTTPHeader_0081CDA0 *headers,
	uint32_t headerCount, int timeout)
{
	int request = 0;
	if (method != 8 && method != 9 && method != 10)
	{
		cHTTPMessage_0081CDA0 *message = new cHTTPMessage_0081CDA0;
		message->AddRef();
		message->mMethod = HTTPMethodName_0081CDA0(method);
		message->mURL = url;
		switch (method)
		{
		case kPost:
			if (body)
			{
				message->mBody = *body;
				message->field_0x64 = bodyFlag;
			}
			else
			{
				message->Release();
				return 0;
			}
			break;
		}
		for (uint32_t i = 0; i < headerCount; ++i)
			message->mHeaders.push_back(headers[i]);
		request = Send_0081CDA0(message, timeout);
		message->Release();
	}
	return request;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
