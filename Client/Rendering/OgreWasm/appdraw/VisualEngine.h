#ifndef APPDRAW_VISUALENGINE_H
#define APPDRAW_VISUALENGINE_H

// the wasm build re hosts the parts of appdraw the render library reaches for.
// the real header sits in Client/Rendering/AppDraw/include and drags in the
// desktop render system, so this copy keeps the same names and shapes and
// leaves out what only the desktop client needed.

#include <G3D/Color4.h>
#include <G3D/Vector3.h>
#include <OgreAxisAlignedBox.h>
#include <OgreColourValue.h>
#include <OgreEdgeListBuilder.h>
#include <OgreMesh.h>
#include <OgrePrerequisites.h>
#include <OgreRenderOperation.h>
#include <OgreRenderWindow.h>
#include <OgreSubMesh.h>
#include <OgreVertexIndexData.h>
#include <string>

namespace RBX::RenderNew {
class Mesh;
class RenderScene;
class TextureProxy;
} // namespace RBX::RenderNew

namespace RBX::ViewNew {
class View;
} // namespace RBX::ViewNew

namespace Ogre {

class Camera;
class RenderWindow;
class SceneManager;
class SubMesh;
class TwoDManager;
class Viewport;

class RbxSubMesh : public SubMesh
{
public:
	RbxSubMesh();
	~RbxSubMesh() override;

	void buildEdgeList();

	bool m_edgeListBuilt;
	EdgeData* m_edgeList;
	AxisAlignedBox m_bounds;
	float m_boundingRadius;
};

Vector3 toOgreVector3(const G3D::Vector3& v);
ColourValue toOgreColour(const G3D::Color4& color);

class VisualEngine
{
public:
	class FrameRateManager
	{
	public:
		struct FrameStats
		{
			FrameStats() : m_frameTime(-1.0f), m_visibleCount(-1.0f), m_renderedCount(-1.0f), m_renderWindow(-1.0f), m_viewport(-1.0f) {}

			float m_frameTime;
			float m_visibleCount;
			float m_renderedCount;
			float m_renderWindow;
			float m_viewport;
		};

		FrameRateManager();

		int getFrameCount() const;
		void addFrame(const FrameStats& entry);
		FrameStats& getFrame(int back);
		float getMedianFrameTime(int count);

	private:
		int m_frameCount;
		FrameStats m_frames[100];
	};

	VisualEngine();
	virtual ~VisualEngine();

	SceneManager* getSceneManager() const { return m_sceneManager; }
	Viewport* getViewport() const { return m_viewport; }
	Camera* getCamera() const { return m_camera; }
	RenderWindow* getRenderWindow() const { return m_renderWindow; }

	/** the page drives the aspect ratio as the canvas resizes */
	void setViewportSize(int width, int height);

	FrameRateManager& getFrameRateManager() { return m_frameRateManager; }

	SubMesh* createSubMesh(MeshPtr& mesh, const unsigned short* indices16, const unsigned int* indices32,
		size_t triangleCount);

	VertexData* createVertexData(const float* positions, size_t vertexCount, const float* normals,
		const ColourValue* colours, const float* textureCoords);

	void setMeshVertexData(MeshPtr& mesh, const float* positions, size_t vertexCount, const float* normals,
		const ColourValue* colours, const float* textureCoords, const Vector3* minimum, const Vector3* maximum);

	MeshPtr createMesh(const char* name, const char* group, const float* positions, size_t vertexCount,
		const float* normals, const ColourValue* colours, const float* textureCoords, const Vector3* minimum,
		const Vector3* maximum);

	RbxSubMesh* createRbxSubMesh(const float* positions, size_t vertexCount, const float* normals,
		const ColourValue* colours, const float* textureCoords, const unsigned short* indices16,
		const unsigned int* indices32, size_t triangleCount, Vector3* minimumOut, Vector3* maximumOut);

	void initialise(int renderSystem, const String& window, int width, int height, int antialiasing,
		std::string logFileName);

	/** the wasm host attaches the page canvas instead of opening a window */
	void attachToCanvas(int width, int height);

private:
	friend class RBX::RenderNew::Mesh;
	friend class RBX::RenderNew::RenderScene;
	friend class RBX::RenderNew::TextureProxy;
	friend class RBX::ViewNew::View;

	SceneManager* m_sceneManager = nullptr;
	Camera* m_camera = nullptr;
	RenderWindow* m_renderWindow = nullptr;
	Viewport* m_viewport = nullptr;
	TwoDManager* m_twoDManager = nullptr;
	FrameRateManager m_frameRateManager;
	unsigned int m_videoMemorySize = 0;
	bool m_use32BitIndices = true;
	bool m_useLargeVertexBuffer = false;
	int m_largeVertexBufferOverride = 0;
	int m_depthBits = 32;
	int m_antialiasing = 0;
	bool m_softwareVertexProcessing = false;
	bool m_textureSquareOnly = false;
	bool m_supportDepthBias = true;
};

extern bool frameRateManagerEnabled;
extern Root* ogreRoot;

unsigned int getVideoMemorySize();
void destroyRoot();

} // namespace Ogre

#endif
