class cStream_005DB4B0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void ReadUint(unsigned int &value);   // +0x24
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void ReadFloat(float &value);         // +0x30
};

class cFloatVector_005DB4B0
{
public:
	void resize(unsigned int count, const float &value);   // 0x00464130
	float &operator[](unsigned int index) { return first[index]; }

private:
	float *first, *last, *capacity;
};

#pragma code_seg(".text$005DB4B0")
cStream_005DB4B0 &LoadFloats_005DB4B0(cStream_005DB4B0 &stream, cFloatVector_005DB4B0 &values)
{
	unsigned int count;
	stream.ReadUint(count);
	if (count < 1000000)
	{
		values.resize(count, 0.0f);
		for (unsigned int i = 0; i < count; ++i)
		{
			float value;
			stream.ReadFloat(value);
			values[i] = value;
		}
	}
	return stream;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_005DB4B0_M.cpp
// replaces-volatile: local count in the reused parameter slot
