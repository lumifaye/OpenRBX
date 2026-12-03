// the wasm tree builds GLG3D/glcalls.h but not glg3dcpp, so the few queries the
// render library makes are answered against the page's webgl2 context here.

#include <GLG3D/glcalls.h>

// GLG3D/glheaders.h and GLES3/gl3.h define some of the same entry points
// differently, so the three calls needed here are declared directly
extern "C" {
void glGetIntegerv(unsigned int pname, int* params);
void glGetFloatv(unsigned int pname, float* params);
void glGetBooleanv(unsigned int pname, unsigned char* params);
}

namespace G3D {

GLint glGetInteger(GLenum which)
{
	// the caller may pass a token that returns several values, so read into an
	// array and hand back the first, exactly as the desktop implementation does
	GLint result[32] = {0};
	glGetIntegerv(which, result);
	return result[0];
}

GLfloat glGetFloat(GLenum which)
{
	GLfloat result[32] = {0.0f};
	glGetFloatv(which, result);
	return result[0];
}

GLboolean glGetBoolean(GLenum which)
{
	GLboolean result[32] = {GL_FALSE};
	glGetBooleanv(which, result);
	return result[0];
}

} // namespace G3D
