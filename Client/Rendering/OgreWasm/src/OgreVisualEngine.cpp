#include "appdraw/VisualEngine.h"

#include "appdraw/RbxSceneManager.h"

#include <G3D/Color4.h>
#include <G3D/Vector3.h>
#include <OgreCamera.h>
#include <OgreHardwareBufferManager.h>
#include <OgreLogManager.h>
#include <OgreMeshManager.h>
#include <OgreRenderWindow.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreStringConverter.h>
#include <OgreViewport.h>

#include <algorithm>

namespace Ogre {

bool frameRateManagerEnabled = true;

Root* ogreRoot = nullptr;

unsigned int videoMemorySize = 128u * 1024u * 1024u;

int sceneManagerCount = 0;

int renderWindowCount = 0;

RbxSubMesh::RbxSubMesh() : m_edgeListBuilt(false), m_edgeList(nullptr) {}

Vector3 toOgreVector3(const G3D::Vector3& v)
{
	return Vector3(v.x, v.y, v.z);
}

ColourValue toOgreColour(const G3D::Color4& color)
{
	return ColourValue(color.r, color.g, color.b, color.a);
}

unsigned int getVideoMemorySize(void)
{
	return videoMemorySize;
}

void destroyRoot(void)
{
	if (ogreRoot != nullptr) {
		delete ogreRoot;
		ogreRoot = nullptr;
	}
}

VisualEngine::FrameRateManager::FrameRateManager() : m_frameCount(0) {}

int VisualEngine::FrameRateManager::getFrameCount() const
{
	return m_frameCount;
}

void VisualEngine::FrameRateManager::addFrame(const FrameStats& entry)
{
	m_frames[m_frameCount % 100] = entry;
	m_frameCount++;
}

VisualEngine::FrameRateManager::FrameStats& VisualEngine::FrameRateManager::getFrame(int back)
{
	int index = (m_frameCount - back) % 100;
	if (index < 0) {
		index += 100;
	}
	return m_frames[index];
}

float VisualEngine::FrameRateManager::getMedianFrameTime(int count)
{
	if (m_frameCount == 0) {
		return 0.0f;
	}
	std::vector<float> times;
	for (int i = 1; i <= count && i <= m_frameCount; i++) {
		float time = getFrame(i).m_frameTime;
		if (time >= 0.0f) {
			times.push_back(time);
		}
	}
	if (times.empty()) {
		return 0.0f;
	}
	std::sort(times.begin(), times.end());
	return times[times.size() / 2];
}

VisualEngine::VisualEngine() = default;

VisualEngine::~VisualEngine() = default;

SubMesh* VisualEngine::createSubMesh(MeshPtr& mesh, const unsigned short* indices16, const unsigned int* indices32,
	size_t triangleCount)
{
	SubMesh* subMesh = mesh->createSubMesh();
	const size_t indexCount = triangleCount * 3;
	HardwareIndexBufferSharedPtr indexBuffer = HardwareBufferManager::getSingleton().createIndexBuffer(
		indices16 != nullptr ? HardwareIndexBuffer::IT_16BIT : HardwareIndexBuffer::IT_32BIT, indexCount,
		HardwareBuffer::HBU_STATIC_WRITE_ONLY
	);
	indexBuffer->writeData(0, indexBuffer->getSizeInBytes(),
		indices16 != nullptr ? (const void*) indices16 : (const void*) indices32, true);
	subMesh->useSharedVertices = true;
	subMesh->indexData->indexBuffer = indexBuffer;
	subMesh->indexData->indexCount = indexCount;
	subMesh->indexData->indexStart = 0;
	return subMesh;
}

VertexData* VisualEngine::createVertexData(const float* positions, size_t vertexCount, const float* normals,
	const ColourValue* colours, const float* textureCoords)
{
	VertexData* vertexData = new VertexData();
	vertexData->vertexCount = vertexCount;
	VertexDeclaration* declaration = vertexData->vertexDeclaration;

	declaration->addElement(0, 0, VET_FLOAT3, VES_POSITION);
	HardwareVertexBufferSharedPtr positionsBuffer = HardwareBufferManager::getSingleton().createVertexBuffer(
		VertexElement::getTypeSize(VET_FLOAT3), vertexCount, HardwareBuffer::HBU_STATIC_WRITE_ONLY
	);
	positionsBuffer->writeData(0, positionsBuffer->getSizeInBytes(), positions, true);
	vertexData->vertexBufferBinding->setBinding(0, positionsBuffer);

	unsigned short source = 1;
	if (normals != nullptr) {
		declaration->addElement(source, 0, VET_FLOAT3, VES_NORMAL);
		HardwareVertexBufferSharedPtr normalBuffer = HardwareBufferManager::getSingleton().createVertexBuffer(
			VertexElement::getTypeSize(VET_FLOAT3), vertexCount, HardwareBuffer::HBU_STATIC_WRITE_ONLY
		);
		normalBuffer->writeData(0, normalBuffer->getSizeInBytes(), normals, true);
		vertexData->vertexBufferBinding->setBinding(source, normalBuffer);
		source++;
	}

	if (colours != nullptr) {
		declaration->addElement(source, 0, VET_COLOUR, VES_DIFFUSE);
		std::vector<RGBA> converted(vertexCount);
		for (size_t i = 0; i < vertexCount; i++) {
			converted[i] = colours[i].getAsRGBA();
		}
		HardwareVertexBufferSharedPtr colourBuffer = HardwareBufferManager::getSingleton().createVertexBuffer(
			VertexElement::getTypeSize(VET_COLOUR), vertexCount, HardwareBuffer::HBU_STATIC_WRITE_ONLY
		);
		colourBuffer->writeData(0, colourBuffer->getSizeInBytes(), &converted[0], true);
		vertexData->vertexBufferBinding->setBinding(source, colourBuffer);
		source++;
	}

	if (textureCoords != nullptr) {
		declaration->addElement(source, 0, VET_FLOAT2, VES_TEXTURE_COORDINATES);
		HardwareVertexBufferSharedPtr uvBuffer = HardwareBufferManager::getSingleton().createVertexBuffer(
			VertexElement::getTypeSize(VET_FLOAT2), vertexCount, HardwareBuffer::HBU_STATIC_WRITE_ONLY
		);
		uvBuffer->writeData(0, uvBuffer->getSizeInBytes(), textureCoords, true);
		vertexData->vertexBufferBinding->setBinding(source, uvBuffer);
		source++;
	}

	return vertexData;
}

void VisualEngine::setMeshVertexData(MeshPtr& mesh, const float* positions, size_t vertexCount, const float* normals,
	const ColourValue* colours, const float* textureCoords, const Vector3* minimum, const Vector3* maximum)
{
	VertexData* vertexData = createVertexData(positions, vertexCount, normals, colours, textureCoords);
	if (mesh->getNumSubMeshes() == 0) {
		mesh->createSubMesh();
	}
	mesh->sharedVertexData = vertexData;

	AxisAlignedBox bounds;
	if (minimum != nullptr && maximum != nullptr) {
		bounds.setExtents(*minimum, *maximum);
	}
	else {
		for (size_t i = 0; i < vertexCount; i++) {
			bounds.merge(Vector3(positions[i * 3], positions[i * 3 + 1], positions[i * 3 + 2]));
		}
	}
	mesh->_setBounds(bounds);
	mesh->_setBoundingSphereRadius(bounds.getHalfSize().length());
}

MeshPtr VisualEngine::createMesh(const char* name, const char* group, const float* positions, size_t vertexCount,
	const float* normals, const ColourValue* colours, const float* textureCoords, const Vector3* minimum,
	const Vector3* maximum)
{
	MeshPtr mesh = MeshManager::getSingleton().create(name, group);
	setMeshVertexData(mesh, positions, vertexCount, normals, colours, textureCoords, minimum, maximum);
	return mesh;
}

RbxSubMesh* VisualEngine::createRbxSubMesh(const float* positions, size_t vertexCount, const float* normals,
	const ColourValue* colours, const float* textureCoords, const unsigned short* indices16,
	const unsigned int* indices32, size_t triangleCount, Vector3* minimumOut, Vector3* maximumOut)
{
	static int counter = 0;
	char name[16];
	snprintf(name, sizeof(name), "rbxw%d", counter++);
	MeshPtr mesh = MeshManager::getSingleton().create(name, ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

	RbxSubMesh* subMesh = new RbxSubMesh();
	VertexData* vertexData = createVertexData(positions, vertexCount, normals, colours, textureCoords);
	subMesh->vertexData = vertexData;

	const size_t indexCount = triangleCount * 3;
	HardwareIndexBufferSharedPtr indexBuffer = HardwareBufferManager::getSingleton().createIndexBuffer(
		indices16 != nullptr ? HardwareIndexBuffer::IT_16BIT : HardwareIndexBuffer::IT_32BIT, indexCount,
		HardwareBuffer::HBU_STATIC_WRITE_ONLY
	);
	indexBuffer->writeData(0, indexBuffer->getSizeInBytes(),
		indices16 != nullptr ? (const void*) indices16 : (const void*) indices32, true);
	subMesh->indexData = new IndexData();
	subMesh->indexData->indexBuffer = indexBuffer;
	subMesh->indexData->indexCount = indexCount;
	subMesh->indexData->indexStart = 0;
	subMesh->operationType = RenderOperation::OT_TRIANGLE_LIST;

	AxisAlignedBox bounds;
	if (minimumOut != nullptr && maximumOut != nullptr) {
		for (size_t i = 0; i < vertexCount; i++) {
			Vector3 position(positions[i * 3], positions[i * 3 + 1], positions[i * 3 + 2]);
			bounds.merge(position);
		}
		*minimumOut = bounds.getMinimum();
		*maximumOut = bounds.getMaximum();
	}
	else {
		for (size_t i = 0; i < vertexCount; i++) {
			bounds.merge(Vector3(positions[i * 3], positions[i * 3 + 1], positions[i * 3 + 2]));
		}
	}
	subMesh->m_bounds = bounds;
	subMesh->m_boundingRadius = bounds.getHalfSize().length();

	// the rbx submesh belongs to a mesh only so the manager can tear it down
	mesh->createSubMesh();
	return subMesh;
}

void VisualEngine::setViewportSize(int width, int height)
{
	if (m_camera == nullptr) {
		return;
	}

	if (height > 0) {
		m_camera->setAspectRatio((float) width / (float) height);
	}

	if (m_viewport != nullptr) {
		m_viewport->setDimensions(0.0f, 0.0f, 1.0f, 1.0f);
	}
}

void VisualEngine::attachToCanvas(int width, int height)
{
	m_renderWindow = ogreRoot != nullptr ? ogreRoot->getAutoCreatedWindow() : nullptr;
	if (m_renderWindow == nullptr && ogreRoot != nullptr) {
		m_renderWindow = ogreRoot->createRenderWindow("wasmwin", width, height, false);
	}
	if (m_renderWindow != nullptr) {
		m_viewport = new Viewport(m_camera, m_renderWindow, 0.0f, 0.0f, 1.0f, 1.0f, 0);
	}
}

void VisualEngine::initialise(int renderSystem, const String& window, int width, int height, int antialiasing,
	std::string logFileName)
{
	(void) renderSystem;
	(void) window;

	if (ogreRoot == nullptr) {
		ogreRoot = new Root("", "", logFileName);

		static RbxSceneManagerFactory factory;
		ogreRoot->addSceneManagerFactory(&factory);

		ResourceGroupManager::getSingleton().addResourceLocation(".", "FileSystem", "General", false);
		ResourceGroupManager::getSingleton().initialiseResourceGroup("General");

		ogreRoot->initialise(false, "OpenRBX");
	}

	m_antialiasing = antialiasing;

	ConfigOptionMap& options = Root::getSingleton().getRenderSystem()->getConfigOptions();
	(void) options;

	char name[8];
	snprintf(name, sizeof(name), "win%d", renderWindowCount++);

	m_renderWindow = ogreRoot->createRenderWindow(name, width, height, false);
	m_sceneManager = ogreRoot->createSceneManager("RbxSceneManager", "SceneManager");
	m_camera = m_sceneManager->createCamera("camera");
	m_viewport = new Viewport(m_camera, m_renderWindow, 0.0f, 0.0f, 1.0f, 1.0f, 0);

	m_useLargeVertexBuffer = getVideoMemorySize() >= 64u * 1024u * 1024u;
	m_supportDepthBias = true;

	LogManager::getSingleton().logMessage("visual engine up on the wasm device");
}

} // namespace Ogre
