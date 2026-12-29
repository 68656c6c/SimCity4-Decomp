//@@block 006DB400
#include <list>
struct G191_006DB400_006DB400 : std::list<int> {
	typedef std::list<int>::iterator It;
	void Fill(It pos, unsigned n, const int &v);
};
#pragma code_seg(".text$006DB400")
void G191_006DB400_006DB400::Fill(It pos, unsigned n, const int &v)
{
	for (; n > 0; --n)
		insert(pos, v);
}
#pragma code_seg()




