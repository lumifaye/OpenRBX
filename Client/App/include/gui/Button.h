#ifndef GUI_BUTTON_H
#define GUI_BUTTON_H

#include "gui/GuiDraw.h"
#include "gui/Widget.h"
#include "util/KeyCode.h"

#include <string>

namespace RBX {

class Verb;

class KeyButton : public Widget
{
private:
	SDLKey keyCode;

protected:
	bool keyIsDown;

	void onDown(const UIEvent& event) override;
	void onUp(const UIEvent& event) override;
	bool isEnabled() override { return isVisible(); }
	GuiResponse process(const GuiEvent& event) override;

public:
	KeyButton(const std::string& name, SDLKey keyCode);
};

class ImageKeyButton : public KeyButton
{
private:
	GuiDrawImage imageDraw;

public:
	ImageKeyButton(Adorn* adorn, const std::string& name, SDLKey keyCode);

	void render2d(Adorn* adorn) override;

	G3D::Vector2 getSize() const override { return imageDraw.getImageSize(); }
};

class ImageWidget : public Widget
{
private:
	GuiDrawImage guiImageDraw;

public:
	ImageWidget(Adorn* adorn, const std::string& name);

	void render2d(Adorn* adorn) override;

	G3D::Vector2 getSize() const override { return guiImageDraw.getImageSize(); }
};

class ImageButton : public VerbWidget
{
protected:
	GuiDrawImage guiImageDraw;

public:
	ImageButton(Adorn* adorn, Verb* verb, const std::string& name);

	void render2d(Adorn* adorn) override;

	void setSize(const G3D::Vector2& size) { guiImageDraw.setImageSize(size); }

	G3D::Vector2 getSize() const override { return guiImageDraw.getImageSize(); }
};

// an image button whose art the client drew itself, for builds that run
// without the downloaded Textures folder
class PaintedImageButton : public ImageButton
{
private:
	G3D::Color4 face;
	G3D::Color4 edge;

public:
	PaintedImageButton(Verb* verb, const std::string& name, const G3D::Color4& face, const G3D::Color4& edge)
		: ImageButton(nullptr, verb, name), face(face), edge(edge)
	{
	}

	void render2d(Adorn* adorn) override;
};

// a palette plate with no verb behind it: it still holds the classic spot in
// the layout, but pressing it does nothing, which is what a host that does
// not implement the verb should show
class InertImageButton : public ImageButton
{
public:
	InertImageButton(const std::string& name, const G3D::Color4& face, const G3D::Color4& edge)
		: ImageButton(nullptr, nullptr, name), face(face), edge(edge)
	{
	}

	void render2d(Adorn* adorn) override;

private:
	G3D::Color4 face;
	G3D::Color4 edge;
};

} // namespace RBX

#endif // GUI_BUTTON_H
