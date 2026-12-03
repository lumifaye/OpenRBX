#ifndef OGRE_COLOURVALUE_H
#define OGRE_COLOURVALUE_H

#include "OgrePrerequisites.h"

namespace Ogre {

typedef uint32 RGBA;
typedef uint32 ARGB;
typedef uint32 ABGR;

class ColourValue
{
public:
	Real r, g, b, a;

	explicit ColourValue(Real red = 1.0f, Real green = 1.0f, Real blue = 1.0f, Real alpha = 1.0f)
		: r(red), g(green), b(blue), a(alpha)
	{
	}

	Real operator[](size_t i) const { return *(&r + i); }
	Real& operator[](size_t i) { return *(&r + i); }

	bool operator==(const ColourValue& rhs) const
	{
		return (r == rhs.r && g == rhs.g && b == rhs.b && a == rhs.a);
	}

	bool operator!=(const ColourValue& rhs) const
	{
		return (r != rhs.r || g != rhs.g || b != rhs.b || a != rhs.a);
	}

	ColourValue operator+(const ColourValue& rhs) const { return ColourValue(r + rhs.r, g + rhs.g, b + rhs.b, a + rhs.a); }
	ColourValue operator-(const ColourValue& rhs) const { return ColourValue(r - rhs.r, g - rhs.g, b - rhs.b, a - rhs.a); }
	ColourValue operator*(Real fScalar) const { return ColourValue(r * fScalar, g * fScalar, b * fScalar, a * fScalar); }
	ColourValue operator*(const ColourValue& rhs) const { return ColourValue(r * rhs.r, g * rhs.g, b * rhs.b, a * rhs.a); }
	ColourValue operator/(Real fScalar) const
	{
		Real fInv = 1.0f / fScalar;
		return ColourValue(r * fInv, g * fInv, b * fInv, a * fInv);
	}

	ColourValue& operator+=(const ColourValue& rhs)
	{
		r += rhs.r; g += rhs.g; b += rhs.b; a += rhs.a;
		return *this;
	}

	ColourValue& operator*=(Real fScalar)
	{
		r *= fScalar; g *= fScalar; b *= fScalar; a *= fScalar;
		return *this;
	}

	friend ColourValue operator*(Real fScalar, const ColourValue& rhs) { return rhs * fScalar; }

	/** packs to the 0x00bbggrr word the client's vertex buffers hold */
	uint32 getAsRGBA(void) const
	{
		uint8 r8 = (uint8) (r * 255.0f);
		uint8 g8 = (uint8) (g * 255.0f);
		uint8 b8 = (uint8) (b * 255.0f);
		uint8 a8 = (uint8) (a * 255.0f);
		return ((uint32) r8 << 24) | ((uint32) g8 << 16) | ((uint32) b8 << 8) | (uint32) a8;
	}

	uint32 getAsARGB(void) const
	{
		uint32 value = 0;
		value |= static_cast<uint32>(a * 255.0f) << 24;
		value |= static_cast<uint32>(r * 255.0f) << 16;
		value |= static_cast<uint32>(g * 255.0f) << 8;
		value |= static_cast<uint32>(b * 255.0f);
		return value;
	}

	static const ColourValue ZERO;
	static const ColourValue Black;
	static const ColourValue White;
	static const ColourValue Red;
	static const ColourValue Green;
	static const ColourValue Blue;
};

} // namespace Ogre

#endif
