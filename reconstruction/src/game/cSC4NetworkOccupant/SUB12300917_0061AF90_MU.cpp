// cSC4NetworkOccupant::GetModelInstances: the network piece puts its own model at its position and
// adds itself, as the only model instance, to the list.

struct cS3DVector3_0061AF90
{
	float x, y, z;

	cS3DVector3_0061AF90() {}
	// by subscript on both sides, as in 0056C990 and 00540AC0
	cS3DVector3_0061AF90 &operator=(const cS3DVector3_0061AF90 &other)
	{
		(*this)[0] = other[0];
		(*this)[1] = other[1];
		(*this)[2] = other[2];
		return *this;
	}
	float &operator[](int axis) { return (&x)[axis]; }
	const float &operator[](int axis) const { return (&x)[axis]; }
};

struct cS3DTransform_0061AF90
{
	unsigned char changeCount;
	unsigned char flags;                    // 1: has a translation
	float rotation[9];
	cS3DVector3_0061AF90 translation;
	float scale;

	void SetTranslation(const cS3DVector3_0061AF90 &position)
	{
		translation = position;
		flags |= 1;
		++changeCount;
	}
};

class cISC4Occupant_0061AF90
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual bool GetPosition(cS3DVector3_0061AF90 *position);                // +0x20
};

class cIS3DModelInstance_0061AF90
{
public:
	virtual void vfn_0x00();
};

class cSC4ModelOccupant_0061AF90
{
public:
	virtual void vfn_0x00();
	virtual void AddRef();                                          // +0x04
	cISC4Occupant_0061AF90 occupant;                                         // +0x04
	char pad_0x08[0x3c - 0x08];
};

// The virtual base gives the pointer at +0x3c that the original reads to
// turn the occupant into a model instance.
class cSC4NetworkOccupant : public cSC4ModelOccupant_0061AF90, public virtual cIS3DModelInstance_0061AF90
{
public:
	void GetModelInstances(int zoom, int rotation, cIS3DModelInstance_0061AF90 **models, int capacity, int *count);

	char pad_0x40[0x64 - 0x40];
	cS3DTransform_0061AF90 transform;                                        // +0x64
};

#pragma code_seg(".text$0061AF90")
void cSC4NetworkOccupant::GetModelInstances(int zoom, int rotation, cIS3DModelInstance_0061AF90 **models, int capacity, int *count)
{
	cS3DVector3_0061AF90 position;
	occupant.GetPosition(&position);
	*count = 0;
	transform.SetTranslation(position);
	models[(*count)++] = this;
	AddRef();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
