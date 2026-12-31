// flags: o1
// cGZWinTextEdit::FindText: searches the text forwards or backwards; -1 when nothing is found.
#include <stddef.h>
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cIGZString.h"
#include "cGZWin.h"
#include "cIGZWinTextEdit.h"
#include "cGZWinTextEdit.h"

template <class B, int N> struct IdxOn_009BE96A {};
template <class B, int N> struct FillOn_009BE96A : FillOn_009BE96A<B, N - 1> { virtual void f(IdxOn_009BE96A<B, N>) = 0; };
template <class B> struct FillOn_009BE96A<B, 0> : B {};

#pragma code_seg(".text$009BE96A")
size_t cGZWinTextEdit::FindText(const char *needle, size_t length, size_t position, bool forward)
{
	if (forward)
	{
		uint32_t found = text.find(needle, position, length);
		return found < text.size() ? found : (uint32_t)-1;
	}
	uint32_t found = text.rfind(needle, position, length);
	return found < text.size() ? found : (uint32_t)-1;
}
#pragma code_seg()
