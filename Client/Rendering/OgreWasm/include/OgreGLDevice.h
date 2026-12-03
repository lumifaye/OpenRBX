#ifndef OGRE_GLDEVICE_H
#define OGRE_GLDEVICE_H

// the one place the wasm ogre facade talks to the browser: a webgl2 context
// on the page's canvas, plus the draw state the client's materials describe.
// everything here mirrors fixed-function semantics, which is what the 2007
// renderer writes, and performs them with small glsl programs instead.

#include "OgrePrerequisites.h"
#include "OgreColourValue.h"
#include "OgreMatrix4.h"
#include "OgreRenderOperation.h"
#include "OgreRenderSystem.h"

namespace Ogre {

namespace gl {

enum PrimitiveType
{
	PT_POINTS = 0,
	PT_LINES = 1,
	PT_LINE_LOOP = 2,
	PT_LINE_STRIP = 3,
	PT_TRIANGLES = 4,
	PT_TRIANGLE_STRIP = 5,
	PT_TRIANGLE_FAN = 6
};

/** packed mesh vertex, exactly the -1 sentinel values the client's arrays end with */
struct Vertex
{
	float position[3];
	float normal[3];
	float uv[2];
	unsigned char colour[4];
};

struct LightState
{
	bool enabled = false;
	bool directional = false;
	float position[3] = { 0.0f, 0.0f, 0.0f };
	float direction[3] = { 0.0f, 0.0f, -1.0f };
	float diffuse[3] = { 0.0f, 0.0f, 0.0f };
	float specular[3] = { 0.0f, 0.0f, 0.0f };
	float attenuation[3] = { 1.0f, 0.0f, 0.0f };
	float spotCutoff = 180.0f;
	float spotDirection[3] = { 0.0f, 0.0f, -1.0f };
};

struct DrawParams
{
	// camera matrices, same row major layout the facade maths uses
	Matrix4 proj;
	Matrix4 view;
	Matrix4 world;
	float cameraPosition[3] = { 0.0f, 0.0f, 0.0f };

	// material
	float ambient[4];
	float diffuse[4];
	float specular[4];
	float shininess;
	float emissive[4];

	// textures
	unsigned int texture;
	unsigned int texture2;
	unsigned int textureCube;
	Matrix4 textureMatrix;
	bool textureEnabled;
	bool textureMatrixEnabled;
	bool environmentMap;

	// lighting
	bool lightingEnabled;
	int lightCount;
	LightState lights[8];
	float sceneAmbient[3];
	bool colorMaterial;
	bool twoSidedLighting;

	// fixed-function fog
	bool fogEnabled;
	float fogColour[3];
	float fogStart;
	float fogEnd;
	float fogDensity;
	int fogMode;

	// blending, depth, culling, alpha test
	bool depthTest;
	bool depthWrite;
	bool cullFace;
	bool cullClockwise;
	unsigned int sourceBlend;
	unsigned int destBlend;
	unsigned int blendEquation;
	float alphaReject;
	bool alphaRejectEnabled;

	// depth offset for the decal planes
	float depthBias;
	float depthBiasSlope;

	// 2d overlay pass: no lighting, no fog, rounded to whole pixels
	bool overlay;
};

/** a unit sphere rendered as a sphere map for the reflection pass */
bool createSphereEnvironmentMap(unsigned int cube, unsigned int& outTexture, int size);
bool createSphereMapFromFilePath(const String& path);

} // namespace gl

class GLDevice
{
public:
	static GLDevice& singleton(void);
	static GLDevice* singletonPtr(void);

	/** attaches to the page's canvas, or 0 when there is no webgl2 */
	bool attach(const char* canvasSelector = "#stage", int width = 800, int height = 600);

	unsigned int width(void) const { return mWidth; }
	unsigned int height(void) const { return mHeight; }
	void resize(unsigned int width, unsigned int height);

	void beginFrame(void);
	void endFrame(void);

	void setViewport(int x, int y, int width, int height);
	void setScissor(int x, int y, int width, int height);
	void setScissorEnabled(bool enabled);
	void clear(bool colour, bool depth, const ColourValue& clearColour, float depthValue, unsigned int stencil);

	unsigned int createTexture(void);
	void destroyTexture(unsigned int texture);
	void uploadTexture(unsigned int texture, int width, int height, const unsigned char* rgba, bool hasAlpha,
		bool mipmaps, bool repeat, bool nearest, bool clampBorder);

	unsigned int createCubeTexture(void);
	void destroyCubeTexture(unsigned int texture);
	void uploadCubeFace(unsigned int texture, int face, int width, int height, const unsigned char* rgba,
		bool hasAlpha, bool mipmaps);

	unsigned int createVertexBuffer(void);
	void destroyVertexBuffer(unsigned int buffer);
	void uploadVertices(unsigned int buffer, const gl::Vertex* vertices, size_t count);

	unsigned int createIndexBuffer(void);
	void destroyIndexBuffer(unsigned int buffer);
	void uploadIndices16(unsigned int buffer, const unsigned short* indices, size_t count);
	void uploadIndices32(unsigned int buffer, const unsigned int* indices, size_t count);

	/** the last vertex buffer uploaded, drawPrimitives uses it for plain draws */
	unsigned int currentVertexBuffer = 0;

	void drawIndexed(gl::PrimitiveType primitive, unsigned int vertexBuffer, unsigned int indexBuffer,
		size_t indexCount, bool indices32, const gl::DrawParams& params);
	void drawOverlayQuad(unsigned int texture, const float quad[8], const float uv[8], const float colour[4]);

	/** draws one render operation through the state in params */
	void drawPrimitives(const RenderOperation& op, const Matrix4& world, const gl::DrawParams& params);

	/** RenderSystem fills this while it walks the scene, the device reads it */
	gl::DrawParams& currentParams(void);
	const gl::DrawParams& currentParams(void) const;

	/** reads a 1x1 pixel back, used by the readiness probe and tests */
	void readPixel(int x, int y, unsigned char out[4]);

private:
	GLDevice() {}

	void applyState(const gl::DrawParams& params);
	void applyLights(const gl::DrawParams& params);
	void applyTextures(const gl::DrawParams& params);
	struct Program;
	Program* program(bool lit, bool textured, bool fog, bool alphaTest, bool overlay);

	static const int MAX_PROGRAMS = 64;
	Program* mPrograms[MAX_PROGRAMS] = { nullptr };

	gl::DrawParams mCurrentParams;

	/** the page's webgl2 context, kept so frame resizes can retarget it */
	int mContext = 0;
	int mViewport[4] = { 0, 0, 0, 0 };

	unsigned int mWidth = 0;
	unsigned int mHeight = 0;
	bool mAttached = false;
	bool mStateValid = true;
	bool mScissorOn = false;

	struct State {
		bool depthTest = true;
		bool depthWrite = true;
		bool cullFace = false;
		bool cullClockwise = false;
		bool blend = false;
		unsigned int sourceBlend = 0;
		unsigned int destBlend = 0;
		unsigned int blendEquation = 0;
		bool scissor = false;
	} mState;
};

} // namespace Ogre

#endif
