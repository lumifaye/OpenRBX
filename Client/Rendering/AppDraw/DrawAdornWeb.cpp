#include "appdraw/HitTest.h"

#include <G3D/platform.h>

#ifdef G3D_WASM

#include "appdraw/DrawAdorn.h"
#include "appdraw/Textures.h"
#include "v8datamodel/PartInstance.h"

#include <G3D/AABox.h>
#include <G3D/CollisionDetection.h>

namespace RBX {

// the web build has no adorn renderer yet. the datamodel still asks these
// for part visuals, so they answer with empty results instead of drawing.
void DrawAdorn::cylinder(
	Adorn* adorn, const G3D::CoordinateFrame& worldC, int axis, float length, float radius, const G3D::Color3& color
)
{
}

void DrawAdorn::surfaceBorder(
	Adorn* adorn, const G3D::Vector3& halfRealSize, float highlight, int surfaceId, const G3D::Color4& color
)
{
}

void DrawAdorn::partSurface(const Part& part, int surfaceId, Adorn* adorn, const G3D::Color4& color) {}

void DrawAdorn::handles3d(
	const G3D::Vector3&, const G3D::CoordinateFrame&, Adorn*, HandleType, const G3D::Vector3&
)
{
}

void DrawAdorn::handles2d(
	const G3D::Vector3&, const G3D::CoordinateFrame&, const G3D::GCamera&, Adorn*, const G3D::Color3&
)
{
}

G3D::ReferenceCountedPointer<TextureProxyBase> Textures::getTextureProxy(Adorn* adorn, const ContentId& id)
{
	return G3D::ReferenceCountedPointer<TextureProxyBase>();
}

// picking is pure math, so it works without a renderer. boxes are enough
// for the part shapes that show up in most places.
bool HitTest::hitTest(const Part& part, G3D::Ray& rayInPartCoords, G3D::Vector3& hitPointInPartCoords, float gridToReal)
{
	if (part.type != Part::BLOCK_PART) {
		return false;
	}

	const G3D::Vector3 halfRealSize = part.gridSize * gridToReal * 0.5;

	return G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(
		rayInPartCoords.origin, rayInPartCoords.direction, G3D::AABox(-halfRealSize, halfRealSize), hitPointInPartCoords
	);
}

} // namespace RBX

#endif // G3D_WASM
