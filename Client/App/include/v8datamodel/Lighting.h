#ifndef V8DATAMODEL_LIGHTING_H
#define V8DATAMODEL_LIGHTING_H

#include "reflection/signal.h"
#include "util/Handle.h"
#include "v8tree/Instance.h"
#include "v8tree/Service.h"

#include <G3D/Color3.h>
#include <G3D/Color4.h>
#ifndef G3D_WASM
#include <GLG3D/LightingParameters.h>
#endif
#include <chrono>
#include <memory>
#include <string>

namespace RBX {

class Sky;

extern char sLighting[];
class Lighting : public DescribedCreatable<Lighting, Instance, sLighting>, public Service
{
private:
#ifndef G3D_WASM
	G3D::LightingParameters skyParameters;
#endif
	G3D::Color3 ambientTop;
	G3D::Color3 ambientBottom;
	bool hasSky;
	G3D::Color4 clearColor;
	std::chrono::seconds timeOfDay;

public:
	Lighting();

	void replaceSky(Sky* sky);

	static Reflection::SignalDesc<Lighting, void(bool)> event_LightingChanged;

	bool isSkySuppressed() const { return !hasSky; }
	void suppressSky(const bool value) { hasSky = !value; }

	std::shared_ptr<Sky> sky;

#ifndef G3D_WASM
	const G3D::LightingParameters& getSkyParameters() const { return skyParameters; }
#endif
	G3D::Color4 getClearColor() const { return clearColor; }
	void setClearColor(G3D::Color4 value);

#ifdef G3D_WASM
	G3D::Color3 getLightColor() const { return G3D::Color3(152 / 255.0f, 137 / 255.0f, 102 / 255.0f); }
#else
	G3D::Color3 getLightColor() const { return skyParameters.lightColor; }
#endif
	void setLightColor(G3D::Color3 value);

	G3D::Color3 getAmbientTop() const { return ambientTop; }
	void setAmbientTop(G3D::Color3 value);

	G3D::Color3 getAmbientBottom() const { return ambientBottom; }
	void setAmbientBottom(G3D::Color3 value);

	std::string getTimeStr() const;
	void setTimeStr(const std::string& value);
	void setTime(std::chrono::seconds value);
	double getGameTime() const;
	double getMinutesAfterMidnight();
	void setMinutesAfterMidnight(double value);

#ifndef G3D_WASM
	float getMoonPhase() { return skyParameters.moonPhase; }
#endif

	G3D::Vector3 getMoonPosition();
	G3D::Vector3 getSunPosition();

#ifndef G3D_WASM
	float getGeographicLatitude() const { return skyParameters.geoLatitude; }
#endif
	void setGeographicLatitude(float value);

	G3D::Color3 getClearColor3() const { return G3D::Color3(clearColor.r, clearColor.g, clearColor.b); }

	void setClearColor3(G3D::Color3 value) { setClearColor(G3D::Color4(value, 1.0f)); }

protected:
	void onChildAdded(Instance* child) override;
	void onChildRemoving(Instance* child) override;
	void onChildChanged(Instance* instance, const PropertyChanged& event) override;
	bool askAddChild(const Instance* instance) const override;

private:
	void fireLightingChanged(bool skyChanged);
};

} // namespace RBX

#endif // V8DATAMODEL_LIGHTING_H
