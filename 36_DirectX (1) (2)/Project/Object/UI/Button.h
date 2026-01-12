#pragma once

class Button : public Transform
{
public:
	// Textbox style button with border
	Button(Vector2 size, wstring text, string fontKey = "D2Coding", float borderWidth = 4.0f);
	// Texture-based button
	Button(wstring textureFile, wstring text, string fontKey = "D2Coding");
	~Button();

	void Update();
	void Render();
	void PostRender();

	// State checks
	bool IsHovered() const { return isHovered; }
	bool IsClicked() const { return isClicked; }

	// Set callback for click event
	void SetOnClick(function<void()> callback) { onClick = callback; }

	// Appearance customization
	void SetText(wstring text) { this->text = text; }
	void SetNormalColor(Vector4 color) { normalColor = color; }
	void SetHoverColor(Vector4 color) { hoverColor = color; }
	void SetClickColor(Vector4 color) { clickColor = color; }
	void SetBorderColor(Vector4 color) { borderColor = color; }
	void SetBorderHoverColor(Vector4 color) { borderHoverColor = color; }

	// Font customization
	void SetFontKey(string key) { fontKey = key; }
	void SetHoverFontKey(string key) { hoverFontKey = key; }

private:
	bool IsMouseOver();

private:
	Object* background = nullptr;
	Object* border = nullptr;  // Border for textbox style
	Vector2 size;
	float borderWidth = 4.0f;
	bool hasTextboxStyle = false;

	wstring text;
	string fontKey;
	string hoverFontKey;

	Vector4 normalColor = { 0.9f, 0.9f, 0.9f, 1.0f };
	Vector4 hoverColor = { 1.0f, 1.0f, 1.0f, 1.0f };
	Vector4 clickColor = { 0.7f, 0.7f, 0.7f, 1.0f };
	Vector4 borderColor = { 0.2f, 0.2f, 0.2f, 1.0f };
	Vector4 borderHoverColor = { 0.0f, 0.5f, 1.0f, 1.0f };

	bool isHovered = false;
	bool isClicked = false;
	bool wasPressed = false;

	function<void()> onClick = nullptr;
};
