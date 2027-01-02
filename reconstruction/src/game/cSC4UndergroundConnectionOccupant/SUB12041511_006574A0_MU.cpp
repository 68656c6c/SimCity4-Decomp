#include "SC4LoadSave.h"
#include "GameVector.h"
#include "cIGZIStream.h"
#include "cSC4PowerPoleOccupant.h"

typedef std::vector<sVF_V3F_C4UB_T2F> tVertices;
// resize() of the list takes the value by reference in the program, by value in the library here (see GameVector.h)
struct tLineOccupants : std::list<cSC4PowerLineOccupant *>
{
	void resize(uint32_t count, cSC4PowerLineOccupant *const &occupant = 0);   // 0x0064BBA0
};
#pragma code_seg(".text$006574A0")
static void ReadPts_006574A0(cIGZIStream *s, tVertices *v)
{
    uint32_t n;
    s->GetUint32(n);
    ResizeVector(*v, n, sVF_V3F_C4UB_T2F());
    for (unsigned i = 0; i < n; i++) {
        s->GetFloat32((*v)[i].x);
        s->GetFloat32((*v)[i].y);
        s->GetFloat32((*v)[i].z);
        s->GetFloat32((*v)[i].u);
        s->GetFloat32((*v)[i].v);
        s->GetUint8((*v)[i].red);
        s->GetUint8((*v)[i].green);
        s->GetUint8((*v)[i].blue);
        s->GetUint8((*v)[i].alpha);
    }
}
#pragma code_seg()
struct S_00657590_006574A0 {
	char unknown_0x00[0x64];
	uint32_t m64;
	tVertices m68;
	tVertices m74;
	tVertices m80;
	tVertices m8c;
	int m98;
	tVertices m9c;
	tVertices ma8;
	int mb4;
	tVertices mb8;
	void *mc4;
	char mc8[0x14c - 0xc8];
	int m14c;
	int m150;
	char pad_0x154[8];
	float m15c[4];
	float m16c;
	char pad_0x170[4];
	int m174;
	bool m178;
	char pad_0x179[0x22c - 0x179];
	float m22c[3];
	char pad_0x238[4];
	uint32_t m23c;
	char m240;
	char ReadBase_006574A0(cIGZIStream *s);
	bool F(cIGZIStream *s);
};
#pragma code_seg(".text$00657590")
bool S_00657590_006574A0::F(cIGZIStream *s)
{
    unsigned short ver;
    int t;
    s->GetUint16(ver);
    if (ver != 2)
    {
        return 0;
    }
    if (ReadBase_006574A0(s))
    {
        s->GetUint32(m64);
        ReadPts_006574A0(s, &m68);
        ReadPts_006574A0(s, &m74);
        ReadPts_006574A0(s, &m80);
        ReadPts_006574A0(s, &m8c);
        ReadPts_006574A0(s, &m9c);
        ReadPts_006574A0(s, &ma8);
        ReadPts_006574A0(s, &mb8);
        s->GetSint32(t);
        m14c = t;
        s->GetSint32(t);
        m150 = t;
        float *p = m15c;
        int n = 4;
        do
        {
            s->GetFloat32(*p);
            p++;
        }
        while (--n);
        s->GetFloat32(m16c);
        s->GetSint32(t);
        m174 = t;
        *s >> m178;
        char *q = 0;
        SC4ReadGZSerializable(*s, 0x26bb767e, (void **)&q, false);
        mc4 = q ? q - 4 : 0;
        SC4ReadGZSerializable(*s, 0x26bb767e, (void **)mc8, false);
        s->GetUint32(m23c);
        p = m22c;
        n = 3;
        do
        {
            s->GetFloat32(*p);
            p++;
        }
        while (--n);
        m178 = 1;
        m240 = 1;
    }
    return s->GetError() == 0;
}
#pragma code_seg()
#pragma code_seg()
struct Pos_0065E510 { float v[4]; };
void __cdecl ReadPos_0065E510(cIGZIStream *s, Pos_0065E510 *p);
struct UOcc_0065E510 {
    char pad_u1[0x48];
    unsigned char m48, m49;
    char pad_0x4a[0x58 - 0x4a];
    float m58;
    char pad_0x5c[0x174 - 0x5c];
    unsigned m174;
    tVertices m178, m184, m190, m19c;
    char pad_0x1a8[4];
    tVertices m1ac, m1b8;
    char pad_0x1c4[0x1f4 - 0x1c4];
    Pos_0065E510 m1f4;
    char pad_0x204[0x234 - 0x204];
    int m234, m238;
    char pad_0x23c[4];
    bool m240, m241, m242;
    char p243;
    float m244[4];
    float m254;
    char m258, m259, m25a, m25b;
    unsigned m25c, m260;
    char ReadBase(cIGZIStream *s);
    bool Read(cIGZIStream *s);
};
#pragma code_seg(".text$0065E510")
bool UOcc_0065E510::Read(cIGZIStream *s)
{
    unsigned short ver;
    int t;
    s->GetUint16(ver);
    if (ver != 3)
        return false;
    if (ReadBase(s))
    {
        s->GetUint8(m48);
        s->GetUint8(m49);
        s->GetFloat32(m58);
        s->GetUint32(m174);
        ReadPts_006574A0(s, &m178);
        ReadPts_006574A0(s, &m184);
        ReadPts_006574A0(s, &m190);
        ReadPts_006574A0(s, &m19c);
        ReadPts_006574A0(s, &m1ac);
        ReadPts_006574A0(s, &m1b8);
        ReadPos_0065E510(s, &m1f4);
        s->GetSint32(t);
        m234 = t;
        s->GetSint32(t);
        m238 = t;
        *s >> m240;
        *s >> m241;
        *s >> m242;
        float *p = m244;
        int n = 4;
        do
        {
            s->GetFloat32(*p);
            p++;
        }
        while (--n);
        s->GetFloat32(m254);
        s->GetUint32(m25c);
        s->GetUint32(m260);
        m259 = 1;
        m25a = 0;
    }
    return s->GetError() == 0;
}
#pragma code_seg()


extern float DAT_00b46778_0064A270;   // 0.0f, start value of a vector
extern bool DAT_00b46764_0064CC20;
void __cdecl ReadTransformOld_005DA930_0061CC00(cIGZIStream &stream, cS3DTransform &transform);   // 0x005DA930

// A new point is a default vector, and that one is made after the vector to resize is known. Our name.
inline void ResizePoints(std::vector<cS3DVector3> &points, uint32_t count)
{
	points.resize(count, cS3DVector3(DAT_00b46778_0064A270));
}

#pragma code_seg(".text$0064EA00")
bool cSC4PowerPoleOccupant::Read(cIGZIStream &stream)
{
	if (!DAT_00b46764_0064CC20)
		StaticInit();
	uint16_t version;
	stream.GetUint16(version);
	if (version < 4)
		return false;
	if (cSC4Occupant::Read(stream))
	{
		if (version < 5)
			ReadTransformOld_005DA930_0061CC00(stream, transform);
		else
			stream >> transform;
		stream.GetFloat32(position.x);
		stream.GetFloat32(position.y);
		stream.GetFloat32(position.z);
		// count, j and k are shared by the loops below: the binary keeps each in one slot throughout
		uint32_t connectionCount, count, j, k;
		stream.GetUint32(connectionCount);
		connections.resize(connectionCount);
		for (uint32_t i = 0; i < connectionCount; i++)
		{
			SC4ReadGZSerializable(stream, 0x9c05c6a, reinterpret_cast<void **>(&connections[i].pole), false);
			stream.GetUint32(count);
			static_cast<tLineOccupants &>(connections[i].lineOccupants).resize(count);
			for (std::list<cSC4PowerLineOccupant *>::iterator it = connections[i].lineOccupants.begin(); it != connections[i].lineOccupants.end(); ++it)
				SC4ReadGZSerializable(stream, 0xc9c05c5d, reinterpret_cast<void **>(&*it), false);
			stream >> connections[i].lineOccupantsInserted;
			stream >> connections[i].ownsWires;
			int32_t cell;
			stream.GetSint32(cell);
			connections[i].cellX = cell;
			stream.GetSint32(cell);
			connections[i].cellZ = cell;
			stream.GetUint32(count);
			connections[i].wires.resize(count);
			for (j = 0; j < count; j++)
			{
				uint32_t pointCount;
				stream.GetUint32(pointCount);
				ResizePoints(connections[i].wires[j], pointCount);
				for (k = 0; k < pointCount; k++)
					stream >> connections[i].wires[j][k];
			}
			stream.GetUint32(count);
			connections[i].waterWires.resize(count);
			for (j = 0; j < count; j++)
			{
				uint32_t pointCount;
				stream.GetUint32(pointCount);
				ResizePoints(connections[i].waterWires[j], pointCount);
				for (k = 0; k < pointCount; k++)
					stream >> connections[i].waterWires[j][k];
			}
		}
		stream.GetUint32(directions);
		int32_t bound;
		stream.GetSint32(bound);
		rotation = bound;
		stream.GetSint32(bound);
		zoom = bound;
		stream.GetSint32(bound);
		cellX = bound;
		stream.GetSint32(bound);
		cellZ = bound;
		InitConnectionPoints();
		for (uint32_t i = 0; i < 4; i++)
			stream >> const_cast<cS3DVector3 &>(connectionPoints[i]);
		ReadPts_006574A0(&stream, &floorVertices);
		ReadPts_006574A0(&stream, &walls[0]);
		ReadPts_006574A0(&stream, &walls[1]);
		stream.GetFloat32(baseHeight);
		stream >> field_0x110;
		stream.GetUint8(drawAttributes.flags);
		stream.GetUint8(drawAttributes.highlight);
		stream.GetFloat32(drawAttributes.opacity);
		stream.GetUint8(distressed);
		model = 0;
	}
	return !stream.GetError();
}
#pragma code_seg()
