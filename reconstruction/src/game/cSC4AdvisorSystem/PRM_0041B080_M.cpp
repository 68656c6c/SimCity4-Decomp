#include "cIGZString.h"
#include "cSC4AdvisorSystem.h"

extern "C" unsigned int __cdecl strlen(const char*);
#pragma intrinsic(strlen)
void __cdecl k41b_free(void*);
int __cdecl k41b_sscanf(const char*, const char*, ...);
struct K41B_Tok { int x[5]; ~K41B_Tok(); };
struct K41B_SS { char* b; char* e; char* c; void Init(char* f, char* l, void* al); };
struct K41B_Str { int vt; K41B_SS s; int x;
  __forceinline K41B_Str(char* f, char* l) { s.b = 0; s.e = 0; s.c = 0; char al; s.Init(f, l, &al); vt = 0xa80810; x = 0; }
  __forceinline ~K41B_Str() { vt = 0xa80810; if (s.b) k41b_free(s.b); }
  void Trim(); char* c_str(); int Strlen(); K41B_Tok* Right(K41B_Tok*, int); void Assign(K41B_Tok*);
};

// Follows a link: two hexadecimal numbers, the advisor and the advice, and a text. A link without two numbers does nothing. The advice
// gets the text behind both numbers. For the advisor number 0x1D that text is run as a script instead. Without an advisor or advice of
// that number, the text behind the first number is run.
#pragma code_seg(".text$0041B080")
bool cSC4AdvisorSystem::DoLink(const cIGZString &link)
{
	uint32_t size = link.Strlen();
	char *data = const_cast<char *>(link.Data());
	K41B_Str text(data, data + size);
	text.Trim();
	{
		uint32_t advisorID = 0, adviceID = 0;
		if (k41b_sscanf(text.c_str(), "%08x%08x", &advisorID, &adviceID) == 2) {
			cISC4Advisor *advisor;
			cISC4Advice *advice;
			if (advisorID != 0x1D && advisorID && (advisor = GetAdvisor(advisorID)) != 0 && adviceID
				&& (advice = advisor->GetAdviceBySessionID(adviceID)) != 0) {
				{
					K41B_Tok right;
					text.Assign(text.Right(&right, text.Strlen() - 16));
				}
				advice->DoLink(reinterpret_cast<cIGZString &>(text));
			} else if (advisorID == 0x1D) {
				PushContextAdvice(0);
				const char *script = text.c_str() + 16;
				int length = strlen(script);
				mScriptingContext->DoBuffer(script, length, script);
				PopContextAdvice();
			} else {
				PushContextAdvice(0);
				const char *script = text.c_str() + 8;
				int length = strlen(script);
				mScriptingContext->DoBuffer(script, length, script);
				PopContextAdvice();
			}
			return true;
		}
	}
	return false;
}
#pragma code_seg()
