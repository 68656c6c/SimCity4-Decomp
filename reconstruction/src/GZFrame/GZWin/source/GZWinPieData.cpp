// flags: o1
// Setter methods of the pie family's data interfaces (names inferred): each
// holds a vector of 0x28-byte elements and sets one field of one element or
// (index -1) of all of them.
#include <stddef.h>
#include <vector>
#include "gzcom.h"
#include "cS3DVector2.h"

struct cPieElem
{
	bool b0;
	uint8_t b1;
	uint8_t pad2[2];
	int32_t i4;
	bool b8;
	uint8_t pad9[3];
	int32_t iC;
	cIGZUnknown *o10;
	uint8_t pad14[0x14];
};

struct cPieElem12 { uint32_t a, b, c; };

class cPieDataA
{
public:
	virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
	virtual void S4(); virtual void S5(); virtual void S6();
	virtual void Reset7(int32_t idx);
	void ResetAll();                               // 0x009B41F1
	void SetSymbolUse(int32_t a, int32_t b, uint32_t idx);   // 0x009B4216
	void SetSymbolCharacter(uint8_t v, uint32_t idx);        // 0x009B42B2
	void SetSymbolSize(int32_t v, uint32_t idx);         // 0x009B430E
	void SetSeriesColor(int32_t v, uint32_t idx);         // 0x009B436A
	uint32_t m4;
	std::vector<cPieElem12> v2;
	std::vector<cPieElem> elems;
};

#pragma code_seg(".text$009B41F1")
void cPieDataA::ResetAll()
{
	for (uint32_t n = v2.size(); n > 0; n--)
		Reset7(-1);
}

#pragma code_seg(".text$009B4216")
void cPieDataA::SetSymbolUse(int32_t a, int32_t b, uint32_t idx)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < elems.size(); idx++)
		{
			if (a == 0)
				elems[idx].b0 = false;
			else
				elems[idx].b0 = true;
			if (b == 0)
				elems[idx].b8 = false;
			else
				elems[idx].b8 = true;
		}
	}
	else if (idx < elems.size())
	{
		if (a == 0)
			elems[idx].b0 = false;
		else
			elems[idx].b0 = true;
		if (b == 0)
			elems[idx].b8 = false;
		else
			elems[idx].b8 = true;
	}
}

#pragma code_seg(".text$009B42B2")
void cPieDataA::SetSymbolCharacter(uint8_t v, uint32_t idx)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < elems.size(); idx++)
			elems[idx].b1 = v;
	}
	else if (idx < elems.size())
		elems[idx].b1 = v;
}

#pragma code_seg(".text$009B430E")
void cPieDataA::SetSymbolSize(int32_t v, uint32_t idx)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < elems.size(); idx++)
			elems[idx].i4 = v;
	}
	else if (idx < elems.size())
		elems[idx].i4 = v;
}

#pragma code_seg(".text$009B436A")
void cPieDataA::SetSeriesColor(int32_t v, uint32_t idx)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < elems.size(); idx++)
			elems[idx].iC = v;
	}
	else if (idx < elems.size())
		elems[idx].iC = v;
}

class cPieDataB
{
public:
	virtual void S0();
	void SetBarColorUse(int32_t a, int32_t b, uint32_t idx);   // 0x009B4975
	void SetBarOutlineColor(int32_t v, uint32_t idx);         // 0x009B4A11
	void SetBarFillColor(int32_t v, uint32_t idx);         // 0x009B4919
	void SetBarPattern(cIGZUnknown *obj, uint32_t idx);   // 0x009B4A6D
	uint32_t m4, m8, mC, m10, m14;
	std::vector<cPieElem> elems;
};

#pragma code_seg(".text$009B4919")
void cPieDataB::SetBarFillColor(int32_t v, uint32_t idx)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < elems.size(); idx++)
			elems[idx].iC = v;
	}
	else if (idx < elems.size())
		elems[idx].iC = v;
}

#pragma code_seg(".text$009B4975")
void cPieDataB::SetBarColorUse(int32_t a, int32_t b, uint32_t idx)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < elems.size(); idx++)
		{
			if (a == 0)
				elems[idx].b0 = false;
			else
				elems[idx].b0 = true;
			if (b == 0)
				elems[idx].b8 = false;
			else
				elems[idx].b8 = true;
		}
	}
	else if (idx < elems.size())
	{
		if (a == 0)
			elems[idx].b0 = false;
		else
			elems[idx].b0 = true;
		if (b == 0)
			elems[idx].b8 = false;
		else
			elems[idx].b8 = true;
	}
}

#pragma code_seg(".text$009B4A11")
void cPieDataB::SetBarOutlineColor(int32_t v, uint32_t idx)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < elems.size(); idx++)
			elems[idx].i4 = v;
	}
	else if (idx < elems.size())
		elems[idx].i4 = v;
}

#pragma code_seg(".text$009B4A6D")
void cPieDataB::SetBarPattern(cIGZUnknown *obj, uint32_t idx)
{
	if (idx < elems.size())
	{
		if (obj)
			obj->AddRef();
		if (elems[idx].o10)
			elems[idx].o10->Release();
		elems[idx].o10 = obj;
	}
}

struct cPieElem36
{
	uint8_t b0;
	uint8_t pad1[3];
	int32_t i4;
	int32_t i8;
	uint8_t pad0C[0x14];
	uint8_t b20;
	uint8_t pad21[3];
};

struct cPieElem28 { int32_t a, b; uint8_t pad[0x14]; };

// (a vector without the capacity pointer)
template <class T>
struct cPieVec
{
	T *start, *finish;
	size_t size() const { return finish - start; }
	T &operator[](size_t i) { return start[i]; }
};

class cPieDataC
{
public:
	virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
	virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7();
	virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11();
	virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
	virtual void S16(); virtual void S17(); virtual void S18();
	virtual void Reset19(int32_t idx);
	void ResetAll();                               // 0x009B581D
	void SetSymbolCharacter(uint8_t v, uint32_t idx);   // 0x009B55A7
	void SetSymbolSize(int32_t v, uint32_t idx);   // 0x009B5601
	void SetSeriesColor(int32_t v, uint32_t idx);   // 0x009B565D
	void SetSeriesLineDrawing(uint8_t v, uint32_t idx);   // 0x009B56B9
	void SetPair(int32_t a, uint32_t idx, int32_t b);   // 0x009B583D
	void SetFloat(float v, uint32_t idx);          // 0x009B58AB
	uint32_t m4, m8;
	cPieVec<float> floats;
	cPieVec<cPieElem36> elems;
	cPieVec<cPieElem28> pairs;
};

#pragma code_seg(".text$009B55A7")
void cPieDataC::SetSymbolCharacter(uint8_t v, uint32_t idx)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < elems.size(); idx++)
			elems[idx].b0 = v;
	}
	else if (idx < elems.size())
		elems[idx].b0 = v;
}

#pragma code_seg(".text$009B5601")
void cPieDataC::SetSymbolSize(int32_t v, uint32_t idx)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < elems.size(); idx++)
			elems[idx].i4 = v;
	}
	else if (idx < elems.size())
		elems[idx].i4 = v;
}

#pragma code_seg(".text$009B565D")
void cPieDataC::SetSeriesColor(int32_t v, uint32_t idx)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < elems.size(); idx++)
			elems[idx].i8 = v;
	}
	else if (idx < elems.size())
		elems[idx].i8 = v;
}

#pragma code_seg(".text$009B56B9")
void cPieDataC::SetSeriesLineDrawing(uint8_t v, uint32_t idx)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < elems.size(); idx++)
			elems[idx].b20 = v;
	}
	else if (idx < elems.size())
		elems[idx].b20 = v;
}

#pragma code_seg(".text$009B581D")
void cPieDataC::ResetAll()
{
	for (uint32_t n = floats.size(); n > 0; n--)
		Reset19(-1);
}

#pragma code_seg(".text$009B583D")
void cPieDataC::SetPair(int32_t a, uint32_t idx, int32_t b)
{
	if (idx == (uint32_t)-1)
	{
		for (idx = 0; idx < pairs.size(); idx++)
		{
			pairs[idx].a = a;
			pairs[idx].b = b;
		}
	}
	else if (idx < pairs.size())
	{
		pairs[idx].a = a;
		pairs[idx].b = b;
	}
}

#pragma code_seg(".text$009B58AB")
void cPieDataC::SetFloat(float v, uint32_t idx)
{
	if (idx == (uint32_t)-1 && floats.size() == 1)
		idx = 0;
	if (idx < floats.size())
		floats[idx] = v;
}

#include <float.h>

// (the data window of the pie family that keeps rows of values at +0x234)
class cPieWinRows
{
public:
	virtual void S0();
	float GetHighestAxisValue(int32_t unused);   // 0x009B5EAC
	float GetLowestAxisValue(int32_t unused);   // 0x009B5F09
	uint8_t pad[0x234 - 4];
	std::vector<std::vector<float> > rows;
};

#pragma code_seg(".text$009B5EAC")
float cPieWinRows::GetHighestAxisValue(int32_t unused)
{
	float m = -FLT_MAX;
	for (uint32_t n = rows.size(), i = 0; i < n; i++)
	{
		float *q = rows[i].begin();
		for (uint32_t k = rows[i].size(); k > 0; k--, q++)
		{
			float f = *q;
			if (f > m)
				m = f;
		}
	}
	return m;
}

#pragma code_seg(".text$009B5F09")
float cPieWinRows::GetLowestAxisValue(int32_t unused)
{
	float m = FLT_MAX;
	for (uint32_t n = rows.size(), i = 0; i < n; i++)
	{
		float *q = rows[i].begin();
		for (uint32_t k = rows[i].size(); k > 0; k--, q++)
		{
			float f = *q;
			if (f < m)
				m = f;
		}
	}
	return m;
}



// (the same for the window that keeps rows of points)
class cPieWinPoints
{
public:
	virtual void S0();
	float GetHighestAxisValue(int32_t axis);   // 0x009B6280
	float GetLowestAxisValue(int32_t axis);   // 0x009B633C
	uint8_t pad[0x234 - 4];
	std::vector<std::vector<cS3DVector2> > rows;
};

#pragma code_seg(".text$009B6280")
float cPieWinPoints::GetHighestAxisValue(int32_t axis)
{
	float m = -FLT_MAX;
	if (axis == 0)
	{
		for (uint32_t n = rows.size(), i = 0; i < n; i++)
		{
			cS3DVector2 *q = rows[i].begin();
			for (uint32_t k = rows[i].size(); k > 0; k--, q++)
			{
				float f = q->x;
				if (f > m)
					m = f;
			}
		}
	}
	else if (axis == 1)
	{
		for (uint32_t n = rows.size(), i = 0; i < n; i++)
		{
			cS3DVector2 *q = rows[i].begin();
			for (uint32_t k = rows[i].size(); k > 0; k--, q++)
			{
				float f = q->y;
				if (f > m)
					m = f;
			}
		}
	}
	return m;
}

#pragma code_seg(".text$009B633C")
float cPieWinPoints::GetLowestAxisValue(int32_t axis)
{
	float m = FLT_MAX;
	if (axis == 0)
	{
		for (uint32_t n = rows.size(), i = 0; i < n; i++)
		{
			cS3DVector2 *q = rows[i].begin();
			for (uint32_t k = rows[i].size(); k > 0; k--, q++)
			{
				float f = q->x;
				if (f < m)
					m = f;
			}
		}
	}
	else if (axis == 1)
	{
		for (uint32_t n = rows.size(), i = 0; i < n; i++)
		{
			cS3DVector2 *q = rows[i].begin();
			for (uint32_t k = rows[i].size(); k > 0; k--, q++)
			{
				float f = q->y;
				if (f < m)
					m = f;
			}
		}
	}
	return m;
}
#pragma code_seg()
