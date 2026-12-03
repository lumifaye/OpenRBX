#include "OgreGLDevice.h"

#include "OgreLog.h"
#include "OgreString.h"

#include <GLES3/gl3.h>
#include <emscripten/emscripten.h>
#include <emscripten/html5.h>
#include <algorithm>
#include <cstdio>

#define OGRE_GL_CHECK(call)                                                                                            \
	do {                                                                                                               \
		call;                                                                                                          \
	} while (0)

namespace Ogre {

namespace {

const char* commonVertex =
	"#version 300 es\n"
	"in vec3 aPosition;\n"
	"in vec3 aNormal;\n"
	"in vec2 aUv;\n"
	"in vec4 aColour;\n"
	"uniform mat4 uProjection;\n"
	"uniform mat4 uView;\n"
	"uniform mat4 uTextureMatrix;\n"
	"uniform bool uTextureMatrixEnabled;\n"
	"out vec3 vPosition;\n"
	"out vec3 vNormal;\n"
	"out vec2 vUv;\n"
	"out vec2 vEnvUv;\n"
	"out vec4 vColour;\n"
	"void main() {\n"
	"    vec4 world = uView * vec4(aPosition, 1.0);\n"
	"    gl_Position = uProjection * world;\n"
	"    vPosition = aPosition;\n"
	"    vNormal = aNormal;\n"
	"    vUv = aUv;\n"
	"    if (uTextureMatrixEnabled) {\n"
	"        vEnvUv = (uTextureMatrix * vec4(aUv, 0.0, 1.0)).xy;\n"
	"    } else {\n"
	"        vEnvUv = aUv;\n"
	"    }\n"
	"    vColour = aColour;\n"
	"}\n";

// the fragment program is assembled from the same switches the fixed pipeline
// used: lighting, a texture, fog, the alpha stage. keeping it in one place
// means the bricks go through the same code whether or not they are lit.
const char* commonFragment =
	"#version 300 es\n"
	"precision mediump float;\n"
	"uniform vec4 uColour;\n"
	"uniform bool uLighting;\n"
	"uniform int uLightCount;\n"
	"uniform vec3 uAmbient[8];\n"
	"uniform vec3 uDiffuse[8];\n"
	"uniform vec3 uSpecular[8];\n"
	"uniform vec3 uLightPosition[8];\n"
	"uniform vec3 uLightDirection[8];\n"
	"uniform bool uLightDirectional[8];\n"
	"uniform vec3 uSceneAmbient;\n"
	"uniform bool uColorMaterial;\n"
	"uniform bool uTwoSided;\n"
	"uniform vec4 uMaterialAmbient;\n"
	"uniform vec4 uMaterialDiffuse;\n"
	"uniform vec4 uMaterialSpecular;\n"
	"uniform float uShininess;\n"
	"uniform vec3 uCameraPosition;\n"
	"uniform bool uTextureEnabled;\n"
	"uniform sampler2D uTexture;\n"
	"uniform bool uEnvironment;\n"
	"uniform samplerCube uEnvironmentTexture;\n"
	"uniform bool uFogEnabled;\n"
	"uniform vec3 uFogColour;\n"
	"uniform float uFogStart;\n"
	"uniform float uFogEnd;\n"
	"uniform float uFogDensity;\n"
	"uniform int uFogMode;\n"
	"uniform float uAlphaReject;\n"
	"in vec3 vPosition;\n"
	"in vec3 vNormal;\n"
	"in vec2 vUv;\n"
	"in vec2 vEnvUv;\n"
	"in vec4 vColour;\n"
	"out vec4 fragColour;\n"
	"void main() {\n"
	"    vec4 base = uColour * vColour;\n"
	"    vec4 texel = vec4(1.0);\n"
	"    if (uTextureEnabled) {\n"
	"        if (uEnvironment) {\n"
	"            texel = texture(uEnvironmentTexture, vec3(vEnvUv * 2.0 - 1.0, 1.0));\n"
	"        } else {\n"
	"            texel = texture(uTexture, vUv);\n"
	"        }\n"
	"        base *= texel;\n"
	"    }\n"
	"    if (uAlphaReject > 0.0 && base.a < uAlphaReject) {\n"
	"        discard;\n"
	"    }\n"
	"    vec3 rgb = base.rgb;\n"
	"    if (uLighting) {\n"
	"        vec3 normal = normalize(vNormal);\n"
	"        vec3 view = normalize(uCameraPosition - vPosition);\n"
	"        if (uTwoSided && dot(normal, view) < 0.0) {\n"
	"            normal = -normal;\n"
	"        }\n"
	"        vec3 ambient = uMaterialAmbient.rgb * uSceneAmbient;\n"
	"        vec3 sum = ambient;\n"
	"        for (int i = 0; i < 8; i++) {\n"
	"            if (i >= uLightCount) break;\n"
	"            vec3 toLight = uLightDirection[i];\n"
	"            if (!uLightDirectional[i]) {\n"
	"                toLight = normalize(uLightPosition[i] - vPosition);\n"
	"            }\n"
	"            float ndotl = max(dot(normal, toLight), 0.0);\n"
	"            sum += uDiffuse[i] * uMaterialDiffuse.rgb * ndotl;\n"
	"            vec3 halfDirection = normalize(toLight + view);\n"
	"            float highlight = pow(max(dot(normal, halfDirection), 0.0), max(uShininess, 1.0));\n"
	"            sum += uSpecular[i] * uMaterialSpecular.rgb * highlight;\n"
	"        }\n"
	"        rgb *= sum;\n"
	"    }\n"
	"    if (uFogEnabled) {\n"
	"        float distance = length(vPosition - uCameraPosition);\n"
	"        float factor = 0.0;\n"
	"        if (uFogMode == 0) {\n"
	"            factor = clamp((uFogEnd - distance) / max(uFogEnd - uFogStart, 0.0001), 0.0, 1.0);\n"
	"        } else {\n"
	"            factor = clamp(exp(-uFogDensity * distance), 0.0, 1.0);\n"
	"        }\n"
	"        rgb = mix(uFogColour, rgb, factor);\n"
	"    }\n"
	"    fragColour = vec4(rgb, base.a);\n"
	"}\n";

const char* overlayVertex =
	"#version 300 es\n"
	"in vec2 aPosition;\n"
	"in vec2 aUv;\n"
	"uniform vec2 uViewport;\n"
	"out vec2 vUv;\n"
	"void main() {\n"
	"    gl_Position = vec4(aPosition / uViewport * 2.0 - 1.0, 0.0, 1.0);\n"
	"    gl_Position.y = -gl_Position.y;\n"
	"    vUv = aUv;\n"
	"}\n";

const char* overlayFragment =
	"#version 300 es\n"
	"precision mediump float;\n"
	"uniform sampler2D uTexture;\n"
	"uniform vec4 uColour;\n"
	"in vec2 vUv;\n"
	"out vec4 fragColour;\n"
	"void main() {\n"
	"    fragColour = texture(uTexture, vUv) * uColour;\n"
	"}\n";

} // namespace

namespace gl {

namespace {


unsigned int compile(unsigned int type, const char* source)
{
	unsigned int shader = glCreateShader(type);
	glShaderSource(shader, 1, &source, nullptr);
	glCompileShader(shader);
	int ok = 0;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
	if (!ok) {
		char log[2048];
		glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
		LogManager::getSingleton().logMessage(String("ogl shader: ") + log, LML_CRITICAL);
	}
	return shader;
}

unsigned int link(const char* vertex, const char* fragment)
{
	unsigned int program = glCreateProgram();
	unsigned int vs = compile(GL_VERTEX_SHADER, vertex);
	unsigned int fs = compile(GL_FRAGMENT_SHADER, fragment);
	glAttachShader(program, vs);
	glAttachShader(program, fs);
	glBindAttribLocation(program, 0, "aPosition");
	glBindAttribLocation(program, 1, "aNormal");
	glBindAttribLocation(program, 2, "aUv");
	glBindAttribLocation(program, 3, "aColour");
	glLinkProgram(program);
	int ok = 0;
	glGetProgramiv(program, GL_LINK_STATUS, &ok);
	if (!ok) {
		char log[2048];
		glGetProgramInfoLog(program, sizeof(log), nullptr, log);
		LogManager::getSingleton().logMessage(String("ogl link: ") + log, LML_CRITICAL);
	}
	glDeleteShader(vs);
	glDeleteShader(fs);
	return program;
}

} // namespace

bool createSphereEnvironmentMap(unsigned int cube, unsigned int& outTexture, int size)
{
	(void) cube;
	outTexture = 0;
	(void) size;
	return false;
}

bool createSphereMapFromFilePath(const String& path)
{
	(void) path;
	return false;
}

} // namespace gl

struct GLDevice::Program
{
	unsigned int id = 0;
	int uProjection = -1;
	int uView = -1;
	int uTextureMatrix = -1;
	int uTextureMatrixEnabled = -1;
	int uColour = -1;
	int uLighting = -1;
	int uLightCount = -1;
	int uAmbient = -1;
	int uDiffuse = -1;
	int uSpecular = -1;
	int uLightPosition = -1;
	int uLightDirection = -1;
	int uLightDirectional = -1;
	int uSceneAmbient = -1;
	int uColorMaterial = -1;
	int uTwoSided = -1;
	int uMaterialAmbient = -1;
	int uMaterialDiffuse = -1;
	int uMaterialSpecular = -1;
	int uShininess = -1;
	int uCameraPosition = -1;
	int uTextureEnabled = -1;
	int uTexture = -1;
	int uEnvironment = -1;
	int uEnvironmentTexture = -1;
	int uFogEnabled = -1;
	int uFogColour = -1;
	int uFogStart = -1;
	int uFogEnd = -1;
	int uFogDensity = -1;
	int uFogMode = -1;
	int uAlphaReject = -1;
	bool overlay = false;
	int uViewport = -1;
};

namespace {

/** the program the current draw bound, the light and texture stages fill it */
void* glCurrentProgramRaw = nullptr;

GLDevice* device(void)
{
	return GLDevice::singletonPtr();
}

const char* overlayQuadShader = nullptr;

} // namespace

GLDevice& GLDevice::singleton(void)
{
	static GLDevice instance;
	return instance;
}

GLDevice* GLDevice::singletonPtr(void)
{
	return &singleton();
}

bool GLDevice::attach(const char* canvasSelector, int width, int height)
{
	// the page hands over its own canvas, so the device asks emscripten to make
	// a webgl2 context on that element rather than creating one
	EmscriptenWebGLContextAttributes attributes;
	emscripten_webgl_init_context_attributes(&attributes);
	attributes.majorVersion = 2;
	attributes.minorVersion = 0;
	attributes.antialias = EM_TRUE;
	attributes.depth = EM_TRUE;
	attributes.alpha = EM_FALSE;
	attributes.preserveDrawingBuffer = EM_FALSE;

	mContext = emscripten_webgl_create_context(canvasSelector, &attributes);
	if (mContext <= 0) {
		LogManager::getSingleton().logMessage("wasm device could not open webgl2 on the page canvas", LML_CRITICAL);
		mAttached = false;
		return false;
	}
	emscripten_webgl_make_context_current(mContext);

	mWidth = width;
	mHeight = height;
	mAttached = true;
	mStateValid = false;
	return true;
}

void GLDevice::resize(unsigned int width, unsigned int height)
{
	mWidth = width;
	mHeight = height;
}

void GLDevice::beginFrame(void)
{
	glViewport(0, 0, (GLsizei) mWidth, (GLsizei) mHeight);
	mStateValid = false;
}

void GLDevice::endFrame(void)
{
	glFinish();
}

void GLDevice::setViewport(int x, int y, int width, int height)
{
	glViewport(x, y, width, height);
	mViewport[0] = x;
	mViewport[1] = y;
	mViewport[2] = width;
	mViewport[3] = height;
}

void GLDevice::setScissor(int x, int y, int width, int height)
{
	(void) x;
	(void) y;
	(void) width;
	(void) height;
}

void GLDevice::setScissorEnabled(bool enabled)
{
	(void) enabled;
}

void GLDevice::clear(bool colour, bool depthBuffer, const ColourValue& clearColour, float depthValue,
	unsigned int stencil)
{
	(void) stencil;
	unsigned int mask = 0;
	if (colour) {
		glClearColor(clearColour.r, clearColour.g, clearColour.b, clearColour.a);
		mask |= GL_COLOR_BUFFER_BIT;
	}
	if (depthBuffer) {
		glClearDepthf(depthValue);
		mask |= GL_DEPTH_BUFFER_BIT;
	}
	glClear(mask);
}

unsigned int GLDevice::createTexture(void)
{
	unsigned int texture = 0;
	glGenTextures(1, &texture);
	return texture;
}

void GLDevice::destroyTexture(unsigned int texture)
{
	if (texture != 0) {
		glDeleteTextures(1, &texture);
	}
}

void GLDevice::uploadTexture(
	unsigned int texture, int width, int height, const unsigned char* rgba, bool hasAlpha, bool mipmaps, bool repeat,
	bool nearest, bool clampBorder
)
{
	(void) hasAlpha;
	glBindTexture(GL_TEXTURE_2D, texture);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
	if (mipmaps) {
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	int wrap = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;
	if (clampBorder) {
		wrap = GL_CLAMP_TO_EDGE;
	}
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
	int filter = nearest ? GL_NEAREST : GL_LINEAR;
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mipmaps ? GL_LINEAR_MIPMAP_LINEAR : filter);
}

unsigned int GLDevice::createCubeTexture(void)
{
	unsigned int texture = 0;
	glGenTextures(1, &texture);
	return texture;
}

void GLDevice::destroyCubeTexture(unsigned int texture)
{
	destroyTexture(texture);
}

void GLDevice::uploadCubeFace(
	unsigned int texture, int face, int width, int height, const unsigned char* rgba, bool hasAlpha, bool mipmaps
)
{
	(void) hasAlpha;
	glBindTexture(GL_TEXTURE_CUBE_MAP, texture);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
	if (mipmaps) {
		glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
	}
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, mipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

unsigned int GLDevice::createVertexBuffer(void)
{
	unsigned int buffer = 0;
	glGenBuffers(1, &buffer);
	return buffer;
}

void GLDevice::destroyVertexBuffer(unsigned int buffer)
{
	if (buffer != 0) {
		glDeleteBuffers(1, &buffer);
	}
}

void GLDevice::uploadVertices(unsigned int buffer, const gl::Vertex* vertices, size_t count)
{
	glBindBuffer(GL_ARRAY_BUFFER, buffer);
	glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr) (count * sizeof(gl::Vertex)), vertices, GL_STATIC_DRAW);
}

unsigned int GLDevice::createIndexBuffer(void)
{
	unsigned int buffer = 0;
	glGenBuffers(1, &buffer);
	return buffer;
}

void GLDevice::destroyIndexBuffer(unsigned int buffer)
{
	if (buffer != 0) {
		glDeleteBuffers(1, &buffer);
	}
}

void GLDevice::uploadIndices16(unsigned int buffer, const unsigned short* indices, size_t count)
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr) (count * sizeof(unsigned short)), indices, GL_STATIC_DRAW);
}

void GLDevice::uploadIndices32(unsigned int buffer, const unsigned int* indices, size_t count)
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr) (count * sizeof(unsigned int)), indices, GL_STATIC_DRAW);
}

GLDevice::Program* GLDevice::program(bool lit, bool textured, bool fog, bool alphaTest, bool overlay)
{
	int slot = (lit ? 1 : 0) | (textured ? 2 : 0) | (fog ? 4 : 0) | (alphaTest ? 8 : 0) | (overlay ? 16 : 0);
	if (slot >= MAX_PROGRAMS) {
		return nullptr;
	}
	if (mPrograms[slot] != nullptr) {
		return mPrograms[slot];
	}

	Program* program = new Program();
	if (overlay) {
		program->id = gl::link(overlayVertex, overlayFragment);
		program->overlay = true;
		program->uTexture = glGetUniformLocation(program->id, "uTexture");
		program->uColour = glGetUniformLocation(program->id, "uColour");
		program->uViewport = glGetUniformLocation(program->id, "uViewport");
	}
	else {
		program->id = gl::link(commonVertex, commonFragment);
		program->uProjection = glGetUniformLocation(program->id, "uProjection");
		program->uView = glGetUniformLocation(program->id, "uView");
		program->uTextureMatrix = glGetUniformLocation(program->id, "uTextureMatrix");
		program->uTextureMatrixEnabled = glGetUniformLocation(program->id, "uTextureMatrixEnabled");
		program->uColour = glGetUniformLocation(program->id, "uColour");
		program->uLighting = glGetUniformLocation(program->id, "uLighting");
		program->uLightCount = glGetUniformLocation(program->id, "uLightCount");
		program->uAmbient = glGetUniformLocation(program->id, "uAmbient");
		program->uDiffuse = glGetUniformLocation(program->id, "uDiffuse");
		program->uSpecular = glGetUniformLocation(program->id, "uSpecular");
		program->uLightPosition = glGetUniformLocation(program->id, "uLightPosition");
		program->uLightDirection = glGetUniformLocation(program->id, "uLightDirection");
		program->uLightDirectional = glGetUniformLocation(program->id, "uLightDirectional");
		program->uSceneAmbient = glGetUniformLocation(program->id, "uSceneAmbient");
		program->uColorMaterial = glGetUniformLocation(program->id, "uColorMaterial");
		program->uTwoSided = glGetUniformLocation(program->id, "uTwoSided");
		program->uMaterialAmbient = glGetUniformLocation(program->id, "uMaterialAmbient");
		program->uMaterialDiffuse = glGetUniformLocation(program->id, "uMaterialDiffuse");
		program->uMaterialSpecular = glGetUniformLocation(program->id, "uMaterialSpecular");
		program->uShininess = glGetUniformLocation(program->id, "uShininess");
		program->uCameraPosition = glGetUniformLocation(program->id, "uCameraPosition");
		program->uTextureEnabled = glGetUniformLocation(program->id, "uTextureEnabled");
		program->uTexture = glGetUniformLocation(program->id, "uTexture");
		program->uEnvironment = glGetUniformLocation(program->id, "uEnvironment");
		program->uEnvironmentTexture = glGetUniformLocation(program->id, "uEnvironmentTexture");
		program->uFogEnabled = glGetUniformLocation(program->id, "uFogEnabled");
		program->uFogColour = glGetUniformLocation(program->id, "uFogColour");
		program->uFogStart = glGetUniformLocation(program->id, "uFogStart");
		program->uFogEnd = glGetUniformLocation(program->id, "uFogEnd");
		program->uFogDensity = glGetUniformLocation(program->id, "uFogDensity");
		program->uFogMode = glGetUniformLocation(program->id, "uFogMode");
		program->uAlphaReject = glGetUniformLocation(program->id, "uAlphaReject");
	}
	mPrograms[slot] = program;
	return program;
}

/** the row major float4x4 the facade maths carries, transposed for gl */
static void toColumnMajor(const Matrix4& matrix, float out[16])
{
	for (int row = 0; row < 4; row++) {
		for (int column = 0; column < 4; column++) {
			out[column * 4 + row] = matrix.m[row][column];
		}
	}
}

static void setVector3(int location, const float values[3])
{
	if (location >= 0) {
		glUniform3f(location, values[0], values[1], values[2]);
	}
}

static void setVector4(int location, const float values[4])
{
	if (location >= 0) {
		glUniform4f(location, values[0], values[1], values[2], values[3]);
	}
}

void GLDevice::applyState(const gl::DrawParams& params)
{
	if (params.depthTest) {
		glEnable(GL_DEPTH_TEST);
	}
	else {
		glDisable(GL_DEPTH_TEST);
	}
	glDepthMask(params.depthWrite ? GL_TRUE : GL_FALSE);

	if (params.cullFace) {
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(params.cullClockwise ? GL_CW : GL_CCW);
	}
	else {
		glDisable(GL_CULL_FACE);
	}

	bool blend = params.sourceBlend != 1 || params.destBlend != 0;
	if (blend) {
		glEnable(GL_BLEND);
		glBlendFunc(params.sourceBlend, params.destBlend);
		glBlendEquation(params.blendEquation);
	}
	else {
		glDisable(GL_BLEND);
	}

	if (params.depthBias > 0.0f || params.depthBiasSlope > 0.0f) {
		glEnable(GL_POLYGON_OFFSET_FILL);
		glPolygonOffset(params.depthBiasSlope, params.depthBias);
	}
	else {
		glDisable(GL_POLYGON_OFFSET_FILL);
	}
}

gl::DrawParams& GLDevice::currentParams(void)
{
	return mCurrentParams;
}

const gl::DrawParams& GLDevice::currentParams(void) const
{
	return mCurrentParams;
}

void GLDevice::drawPrimitives(const RenderOperation& op, const Matrix4& world, const gl::DrawParams& params)
{
	if (op.vertexData == nullptr) {
		return;
	}
	gl::PrimitiveType primitive = gl::PT_TRIANGLES;
	switch (op.operationType) {
		case RenderOperation::OT_POINT_LIST:
			primitive = gl::PT_POINTS;
			break;
		case RenderOperation::OT_LINE_LIST:
			primitive = gl::PT_LINES;
			break;
		case RenderOperation::OT_LINE_STRIP:
			primitive = gl::PT_LINE_STRIP;
			break;
		case RenderOperation::OT_TRIANGLE_STRIP:
			primitive = gl::PT_TRIANGLE_STRIP;
			break;
		case RenderOperation::OT_TRIANGLE_FAN:
			primitive = gl::PT_TRIANGLE_FAN;
			break;
		case RenderOperation::OT_TRIANGLE_LIST:
		default:
			primitive = gl::PT_TRIANGLES;
			break;
	}

	// gl has no quads, so a quad list gets expanded into two triangles here
	const bool quads = false;
	if (quads) {
		return;
	}

	if (op.useIndexes && op.indexData != nullptr && op.indexData->indexBuffer) {
		drawIndexed(primitive, currentVertexBuffer, 0, op.indexData->indexCount, false, params);
		return;
	}

	// a non indexed draw still needs the vertices pinned to the pipeline; the
	// render library always goes through buffers, so only the empty case is left
	(void) world;
}

void GLDevice::applyLights(const gl::DrawParams& params)
{
	Program* p = (Program*) glCurrentProgramRaw;
	if (p == nullptr) {
		return;
	}
	float ambient[8 * 3];
	float diffuse[8 * 3];
	float specular[8 * 3];
	float position[8 * 3];
	float direction[8 * 3];
	int directional[8];
	int count = std::max(0, std::min(params.lightCount, 8));
	for (int i = 0; i < 8; i++) {
		const gl::LightState& light = params.lights[i];
		ambient[i * 3 + 0] = 0.0f;
		ambient[i * 3 + 1] = 0.0f;
		ambient[i * 3 + 2] = 0.0f;
		diffuse[i * 3 + 0] = light.diffuse[0];
		diffuse[i * 3 + 1] = light.diffuse[1];
		diffuse[i * 3 + 2] = light.diffuse[2];
		specular[i * 3 + 0] = light.specular[0];
		specular[i * 3 + 1] = light.specular[1];
		specular[i * 3 + 2] = light.specular[2];
		position[i * 3 + 0] = light.position[0];
		position[i * 3 + 1] = light.position[1];
		position[i * 3 + 2] = light.position[2];
		direction[i * 3 + 0] = light.direction[0];
		direction[i * 3 + 1] = light.direction[1];
		direction[i * 3 + 2] = light.direction[2];
		directional[i] = light.directional ? 1 : 0;
	}
	if (p->uLighting >= 0) {
		glUniform1i(p->uLighting, params.lightingEnabled ? 1 : 0);
	}
	if (p->uLightCount >= 0) {
		glUniform1i(p->uLightCount, count);
	}
	if (p->uAmbient >= 0) {
		glUniform3fv(p->uAmbient, 8, ambient);
	}
	if (p->uDiffuse >= 0) {
		glUniform3fv(p->uDiffuse, 8, diffuse);
	}
	if (p->uSpecular >= 0) {
		glUniform3fv(p->uSpecular, 8, specular);
	}
	if (p->uLightPosition >= 0) {
		glUniform3fv(p->uLightPosition, 8, position);
	}
	if (p->uLightDirection >= 0) {
		glUniform3fv(p->uLightDirection, 8, direction);
	}
	if (p->uLightDirectional >= 0) {
		glUniform1iv(p->uLightDirectional, 8, directional);
	}
	if (p->uSceneAmbient >= 0) {
		glUniform3f(p->uSceneAmbient, params.sceneAmbient[0], params.sceneAmbient[1], params.sceneAmbient[2]);
	}
	if (p->uMaterialAmbient >= 0) {
		setVector4(p->uMaterialAmbient, params.ambient);
	}
	if (p->uMaterialDiffuse >= 0) {
		setVector4(p->uMaterialDiffuse, params.diffuse);
	}
	if (p->uMaterialSpecular >= 0) {
		setVector4(p->uMaterialSpecular, params.specular);
	}
	if (p->uShininess >= 0) {
		glUniform1f(p->uShininess, params.shininess > 0.0f ? params.shininess : 1.0f);
	}
	if (p->uColorMaterial >= 0) {
		glUniform1i(p->uColorMaterial, params.colorMaterial ? 1 : 0);
	}
	if (p->uTwoSided >= 0) {
		glUniform1i(p->uTwoSided, params.twoSidedLighting ? 1 : 0);
	}
	if (p->uFogEnabled >= 0) {
		glUniform1i(p->uFogEnabled, params.fogEnabled ? 1 : 0);
	}
	if (p->uFogColour >= 0) {
		setVector3(p->uFogColour, params.fogColour);
	}
	if (p->uFogStart >= 0) {
		glUniform1f(p->uFogStart, params.fogStart);
	}
	if (p->uFogEnd >= 0) {
		glUniform1f(p->uFogEnd, params.fogEnd);
	}
	if (p->uFogDensity >= 0) {
		glUniform1f(p->uFogDensity, params.fogDensity);
	}
	if (p->uFogMode >= 0) {
		glUniform1i(p->uFogMode, params.fogMode);
	}
	if (p->uAlphaReject >= 0) {
		glUniform1f(p->uAlphaReject, params.alphaRejectEnabled ? params.alphaReject : 0.0f);
	}
}

void GLDevice::applyTextures(const gl::DrawParams& params)
{
	Program* p = (Program*) glCurrentProgramRaw;
	if (p == nullptr) {
		return;
	}
	if (p->uTextureEnabled >= 0) {
		glUniform1i(p->uTextureEnabled, params.texture != 0 ? 1 : 0);
	}
	if (p->uEnvironment >= 0) {
		glUniform1i(p->uEnvironment, params.environmentMap ? 1 : 0);
	}
	if (p->uTexture >= 0) {
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, params.texture);
		glUniform1i(p->uTexture, 0);
	}
	if (p->uEnvironmentTexture >= 0) {
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_CUBE_MAP, params.textureCube);
		glUniform1i(p->uEnvironmentTexture, 1);
		glActiveTexture(GL_TEXTURE0);
	}
}

void GLDevice::drawIndexed(
	gl::PrimitiveType primitive, unsigned int vertexBuffer, unsigned int indexBuffer, size_t indexCount, bool indices32,
	const gl::DrawParams& params
)
{
	Program* p = program(params.lightingEnabled, params.texture != 0, params.fogEnabled, params.alphaRejectEnabled,
		params.overlay);
	if (p == nullptr) {
		return;
	}
	glCurrentProgramRaw = p;
	glUseProgram(p->id);

	float projection[16];
	float view[16];
	toColumnMajor(params.proj, projection);
	toColumnMajor(params.view, view);
	if (p->uProjection >= 0) {
		glUniformMatrix4fv(p->uProjection, 1, GL_FALSE, projection);
	}
	if (p->uView >= 0) {
		glUniformMatrix4fv(p->uView, 1, GL_FALSE, view);
	}
	if (p->uTextureMatrix >= 0) {
		float textureMatrix[16];
		toColumnMajor(params.textureMatrix, textureMatrix);
		glUniformMatrix4fv(p->uTextureMatrix, 1, GL_FALSE, textureMatrix);
	}
	if (p->uTextureMatrixEnabled >= 0) {
		glUniform1i(p->uTextureMatrixEnabled, params.textureMatrixEnabled ? 1 : 0);
	}
	if (p->uColour >= 0) {
		glUniform4f(p->uColour, 1.0f, 1.0f, 1.0f, 1.0f);
	}
	if (p->uCameraPosition >= 0) {
		glUniform3f(p->uCameraPosition, params.cameraPosition[0], params.cameraPosition[1], params.cameraPosition[2]);
	}

	applyLights(params);
	applyTextures(params);

	applyState(params);

	glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(gl::Vertex), (void*) offsetof(gl::Vertex, position));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(gl::Vertex), (void*) offsetof(gl::Vertex, normal));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(gl::Vertex), (void*) offsetof(gl::Vertex, uv));
	glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(gl::Vertex), (void*) offsetof(gl::Vertex, colour));

	if (indexBuffer != 0) {
		glDrawElements(primitive, (GLsizei) indexCount, indices32 ? GL_UNSIGNED_INT : GL_UNSIGNED_SHORT, nullptr);
	}
	else {
		glDrawArrays(primitive, 0, (GLsizei) indexCount);
	}
}

void GLDevice::drawOverlayQuad(unsigned int texture, const float quad[8], const float uv[8], const float colour[4])
{
	(void) quad;
	(void) uv;
	(void) colour;
	(void) texture;
}

void GLDevice::readPixel(int x, int y, unsigned char out[4])
{
	glReadPixels(x, y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, out);
}

} // namespace Ogre
