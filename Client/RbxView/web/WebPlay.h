#ifndef RBXVIEW_WEB_WEBPLAY_H
#define RBXVIEW_WEB_WEBPLAY_H

#include <G3D/CoordinateFrame.h>

#include <memory>
#include <string>

namespace RBX {

class DataModel;
class Workspace;

namespace Network {
class Player;
}

namespace Web {

class WebInput;

// a live session: the datamodel runs at a steady step, a character walks
// around it, and the page can pull a scene snapshot at any time.
class WebPlay
{
public:
	WebPlay();
	~WebPlay();

	WebPlay(const WebPlay&) = delete;
	WebPlay& operator=(const WebPlay&) = delete;

	bool load(const std::string& placeXml, std::string& error);
	void step(float dt);

	void createInput();
	WebInput* getInput() const { return input.get(); }

	Workspace* getWorkspace() const;
	std::shared_ptr<DataModel> getDataModel() const { return dataModel; }

	bool isLoaded() const { return dataModel != nullptr; }

private:
	void createCharacter();
	void placeCameraBehindCharacter();

	std::shared_ptr<DataModel> dataModel;
	std::unique_ptr<WebInput> input;
	G3D::CoordinateFrame spawnFrame;
};

} // namespace Web
} // namespace RBX

#endif // RBXVIEW_WEB_WEBPLAY_H
