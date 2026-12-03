// owns a live wasm session. the page calls load() once and step() on every
// animation frame; everything else is the engine doing its usual work.
#include "rbxgraphics/TextureProxyBase.h"

#include "WebPlay.h"

#include "WebInput.h"
#include "humanoid/Humanoid.h"
#include "network/Player.h"
#include "network/Players.h"
#include "security/SecurityContext.h"
#include "util/ContentProvider.h"
#include "util/Profiling.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/factoryregistration.h"
#include "v8xml/SerializerV2.h"
#include "v8world/Controller.h"
#include "v8world/World.h"

#include <G3D/CoordinateFrame.h>
#include <G3D/Matrix3.h>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <sstream>

namespace RBX {
namespace Web {

namespace {

// the character the engine ships in fonts/character.rbxm, in grid units
struct PartTemplate
{
	const char* name;
	G3D::Vector3 size;
	BrickColor color;
	G3D::Vector3 offset;
};

const PartTemplate characterParts[] = {
	{"Head", G3D::Vector3(2.0f, 1.0f, 1.0f), BrickColor::legoYellow(), G3D::Vector3(0.0f, 0.5f, 0.0f)},
	{"Torso", G3D::Vector3(2.0f, 2.0f, 1.0f), BrickColor::legoBlue(), G3D::Vector3(0.0f, -1.0f, 0.0f)},
	{"Left Arm", G3D::Vector3(1.0f, 2.0f, 1.0f), BrickColor::legoYellow(),
	 G3D::Vector3(-1.5f, -1.0f, 0.0f)},
	{"Right Arm", G3D::Vector3(1.0f, 2.0f, 1.0f), BrickColor::legoYellow(),
	 G3D::Vector3(1.5f, -1.0f, 0.0f)},
	{"Left Leg", G3D::Vector3(1.0f, 2.0f, 1.0f), BrickColor::legoGreen(),
	 G3D::Vector3(-0.5f, -3.0f, 0.0f)},
	{"Right Leg", G3D::Vector3(1.0f, 2.0f, 1.0f), BrickColor::legoGreen(),
	 G3D::Vector3(0.5f, -3.0f, 0.0f)},
};

PartInstance* makePart(ModelInstance* model, const PartTemplate& partTemplate, const G3D::CoordinateFrame& origin)
{
	std::shared_ptr<PartInstance> part = Creatable<Instance>::create<PartInstance>();
	part->setName(partTemplate.name);
	part->setPartSizeXml(partTemplate.size);
	part->setColor(partTemplate.color);
	part->setAnchored(false);
	part->setParent(model);
	part->setCoordinateFrame(G3D::CoordinateFrame(
		origin.rotation, origin.pointToWorldSpace(partTemplate.offset)
	));
	return part.get();
}

G3D::Vector3 findSpawnPoint(Workspace* workspace)
{
	G3D::Vector3 best(0.0f, 100.0f, 0.0f);
	bool found = false;

	workspace->visitDescendents([&best, &found](const std::shared_ptr<Instance>& instance) {
		if (!found) {
			if (SpawnLocation* spawn = dynamic_cast<SpawnLocation*>(instance.get())) {
				best = spawn->getCoordinateFrame().translation;
				best.y += 8.0f;
				found = true;
			}
		}
	});

	return best;
}

} // namespace

WebPlay::WebPlay() = default;

WebPlay::~WebPlay()
{
	if (dataModel) {
		DataModel::closeDataModel(dataModel, false);
	}
}

void WebPlay::createInput()
{
	if (dataModel && !input) {
		input = std::make_unique<WebInput>(dataModel.get());
		dataModel->create<ControllerService>()->setHardwareDevice(input.get());
	}
}

Workspace* WebPlay::getWorkspace() const
{
	return dataModel ? dataModel->getWorkspace() : nullptr;
}

bool WebPlay::load(const std::string& placeXml, std::string& error)
{
	try {
		Profiling::init(true);

		std::error_code fsError;
		std::filesystem::create_directories("/content", fsError);

		static FactoryRegistrator registerFactoryObjects;

		dataModel = DataModel::createDataModel();

		{
			std::istringstream stream(placeXml);
			SerializerV2 serializer;
			serializer.loadXML(stream, dataModel.get());
		}

		createCharacter();

		DataModel::Lock lock(dataModel);
		dataModel->step(1.0f / 60.0f);
		placeCameraBehindCharacter();

		return true;
	}
	catch (const std::exception& e) {
		error = e.what();
		return false;
	}
}

void WebPlay::createCharacter()
{
	Workspace* workspace = getWorkspace();
	if (!workspace) {
		throw std::runtime_error("the place has no workspace");
	}

	std::shared_ptr<ModelInstance> character = Creatable<Instance>::create<ModelInstance>();
	character->setName("Player");

	const G3D::CoordinateFrame origin(G3D::Matrix3::identity(), findSpawnPoint(workspace));

	for (const PartTemplate& partTemplate : characterParts) {
		makePart(character.get(), partTemplate, origin);
	}

	std::shared_ptr<Humanoid> humanoid = Creatable<Instance>::create<Humanoid>();
	humanoid->setParent(character.get());

	character->setParent(workspace);
	character->setControllerType(Controller::PLAYER_CONTROLLER);

	for (unsigned int i = 0; i < character->numChildren(); ++i) {
		if (PartInstance* part = dynamic_cast<PartInstance*>(character->getChild(i))) {
			PartInstance::setLocked(part, false);
		}
	}

	character->makeJoints();
	humanoid->buildJoints();

	// a client session always has a players service, and the whole controller
	// stack hangs off the local player it holds. creating a Player needs a
	// trusted host identity, which is what this entry point is.
	Network::Players* players = nullptr;
	{
		Security::Impersonator impersonator(Security::CmdLine);
		players = dataModel->create<Network::Players>();
		players->createLocalPlayer(1);
	}

	Network::Player* player = players->getLocalPlayer();
	player->setCharacter(character.get());

	workspace->setDefaultMouseCommand();

	workspace->getCamera()->setCameraType(Camera::CUSTOM_CAMERA);
	workspace->getCamera()->setCameraSubject(humanoid.get());
}

void WebPlay::placeCameraBehindCharacter()
{
	Workspace* workspace = getWorkspace();
	Camera* camera = workspace->getCamera();
	ModelInstance* character = Network::Players::findLocalCharacter(workspace);

	if (!character || !camera) {
		return;
	}

	G3D::Vector3 position = character->getLocation().translation;
	// behind and above the character, tipped down at it. the camera looks down
	// its local +z, so a positive angle here pitches it toward the ground
	const G3D::CoordinateFrame frame(
		G3D::Matrix3::fromEulerAnglesXYZ(0.2f, 0.0f, 0.0f), position + G3D::Vector3(0.0f, 2.5f, 12.0f)
	);

	camera->setCameraType(Camera::CUSTOM_CAMERA);
	camera->setCameraCoordinateFrameNoLerp(frame);
	camera->setCameraFocus(G3D::CoordinateFrame(position));
}

void WebPlay::step(float dt)
{
	if (!dataModel) {
		return;
	}

	DataModel::Lock lock(dataModel);
	dataModel->step(dt);
}

} // namespace Web
} // namespace RBX
