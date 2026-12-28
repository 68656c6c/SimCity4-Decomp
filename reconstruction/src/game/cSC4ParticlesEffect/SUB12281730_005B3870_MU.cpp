extern float DAT_00b0a664_005B3870;   // 1.0f
extern float DAT_00b22d70_005B3870;   // fill value of an unset vector component (see 0x005B2B50)
#include <math.h>
#include "cRZAutoRefCount.h"
#pragma intrinsic(sqrt)
struct Vec3_005B3870
{
    float x, y, z;
    Vec3_005B3870() : x(DAT_00b22d70_005B3870), y(DAT_00b22d70_005B3870), z(DAT_00b22d70_005B3870) {}
    Vec3_005B3870(float px, float py, float pz) : x(px), y(py), z(pz) {}
    Vec3_005B3870(const Vec3_005B3870 &o) : x(o.x), y(o.y), z(o.z) {}
    Vec3_005B3870 &operator=(const Vec3_005B3870 &o) { x = o[0]; y = o[1]; z = o[2]; return *this; }
    Vec3_005B3870 operator-(const Vec3_005B3870 &o) const { return Vec3_005B3870(x - o.x, y - o.y, z - o.z); }
    Vec3_005B3870 operator*(float f) const { return Vec3_005B3870(x * f, y * f, z * f); }
    float operator[](int i) const { return (&x)[i]; }
    float &operator[](int i) { return i == 0 ? x : i == 1 ? y : z; }
    Vec3_005B3870 &operator-=(const Vec3_005B3870 &o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    Vec3_005B3870 &operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
    float Length() const { return (float)sqrt((x * x + z * z) + y * y); }
};
inline Vec3_005B3870 Cross_005B3870(const Vec3_005B3870 &a, const Vec3_005B3870 &b) { return Vec3_005B3870(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
struct Matrix3_005B3870
{
    Vec3_005B3870 rows[3];
    inline Matrix3_005B3870() {}
    Matrix3_005B3870 &operator=(const Matrix3_005B3870 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; return *this; }
    void SetColumn(int column, const Vec3_005B3870 &v) { rows[0][column] = v.x; rows[1][column] = v.y; rows[2][column] = v.z; }
    // product with the transposed matrix
    Vec3_005B3870 InverseRotate(const Vec3_005B3870 &v) const
    {
        return Vec3_005B3870(rows[0].x * v.x + (rows[1].x * v.y + rows[2].x * v.z), rows[0].y * v.x + (rows[1].y * v.y + rows[2].y * v.z),
            rows[0].z * v.x + (rows[1].z * v.y + rows[2].z * v.z));
    }
};
struct cS3DTransform_005B3870
{
    unsigned char serial;   // +0x0, change counter
    unsigned char flags;    // +0x1
    Matrix3_005B3870 rotation;       // +0x4
    Vec3_005B3870 position;          // +0x28
    float scale;            // +0x34
    void SetRotation(const Matrix3_005B3870 &r) { rotation = r; flags |= 4; serial++; }
};
// reference-counted without virtual calls
struct ParticlesDescription_005B3870
{
    unsigned int AddRef();
    unsigned int Release();        // 0x005B1C80
    char pad_0x0[0xc];
    float lifeLow, lifeHigh;       // +0xc, TODO(layout): names guessed
    char pad_0x14[0x34];
    float field_0x48, field_0x4c;  // +0x48
};
class cSC4ParticlesEffect_005B3870
{
public:
    virtual void SetTarget(const Vec3_005B3870 &target);   // TODO(layout): slot 12 of the vtable
    char pad_0x4[0x20];
    cRZAutoRefCount<ParticlesDescription_005B3870> description;   // +0x24
    char pad_0x28[0x64];
    cS3DTransform_005B3870 local;                 // +0x8c
    cS3DTransform_005B3870 parent;                // +0xc4
    char pad_0xfc[0x40];
    Vec3_005B3870 field_0x13c;                    // +0x13c, scaled by half the square of the mean life
    char pad_0x148[0x84];
    float field_0x1cc;                   // +0x1cc
};
#pragma code_seg(".text$005B3870")
void cSC4ParticlesEffect_005B3870::SetTarget(const Vec3_005B3870 &target)
{
    Vec3_005B3870 point = target;
    point -= parent.position;
    point *= DAT_00b0a664_005B3870 / parent.scale;
    point = parent.rotation.InverseRotate(point);
    point = local.rotation.InverseRotate(point - local.position);
    float life = (float)((description->lifeHigh + description->lifeLow) * 0.5);
    float halfSquare = life * life * 0.5;
    Vec3_005B3870 fall = field_0x13c * halfSquare;
    Vec3_005B3870 direction = point - fall;
    float distance = direction.Length();
    if (distance > 0.0f)
    {
        direction *= DAT_00b0a664_005B3870 / distance;
    }
    Vec3_005B3870 side(-direction[2], 0.0f, direction[0]);
    Matrix3_005B3870 basis;
    basis.SetColumn(0, direction);
    float sideLength = side.Length();
    if (sideLength > 0.0f)
    {
        Vec3_005B3870 axis = side * (DAT_00b0a664_005B3870 / sideLength);
        basis.SetColumn(2, axis);
        basis.SetColumn(1, Cross_005B3870(axis, direction));
    }
    else
    {
        basis.SetColumn(1, Vec3_005B3870(0.0f, 0.0f, 0.0f));
        basis.SetColumn(2, Vec3_005B3870(0.0f, 0.0f, 1.0f));
    }
    local.SetRotation(basis);
    float average = (float)((description->field_0x4c + description->field_0x48) * 0.5);
    field_0x1cc = 1.0f / life / average * distance;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
