#ifndef RBXVIEW_WEB_WEBSCENE_H
#define RBXVIEW_WEB_WEBSCENE_H

#include <string>

namespace RBX {

class Workspace;

namespace Web {

// appends {"camera": ..., "parts": [...]} to out
void writeScene(std::string& out, Workspace* workspace, const char* cameraJson);

} // namespace Web
} // namespace RBX

#endif // RBXVIEW_WEB_WEBSCENE_H
