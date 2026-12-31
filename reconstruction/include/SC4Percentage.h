#ifndef SC4_SC4PERCENTAGE_H
#define SC4_SC4PERCENTAGE_H

// SC4Percentage: a share, held as a fraction (0.01 for one percent). The class name is the game's (Mac symbols), the members' names are ours.
struct SC4Percentage
{
	float GetPercent() const { return value * 100.0f; }
	__forceinline void SetPercent(float pct) { value = pct * 0.01f; }
	SC4Percentage() : value(0.0f) {}
	SC4Percentage(float newValue) : value(newValue) {}
	operator float() const { return value; }
	SC4Percentage &operator=(float v) { value = v; return *this; }
	SC4Percentage &operator+=(float v) { value += v; return *this; }
	SC4Percentage &operator/=(float v) { value /= v; return *this; }
	float value;
};

#endif
