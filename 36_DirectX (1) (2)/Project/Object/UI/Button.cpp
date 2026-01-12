#include "Framework.h"
#include "Button.h"

Button::Button(Vector2 size, wstring text, string fontKey, float borderWidth)
	: size(size), text(text), fontKey(fontKey), hoverFontKey(fontKey), borderWidth(borderWidth)
{
	hasTextboxStyle = true;

	// Create border (outer rectangle - slightly larger)
	Vector2 borderSize = { size.x + borderWidth * 2, size.y + borderWidth * 2 };
	border = new Object(borderSize);
	border->SetColor(borderColor);

	// Create background (inner rectangle)
	background = new Object(size);
	background->SetColor(normalColor);
}

Button::Button(wstring textureFile, wstring text, string fontKey)
	: text(text), fontKey(fontKey), hoverFontKey(fontKey)
{
	hasTextboxStyle = false;
	background = new Object(textureFile);
	size = background->GetTextureSize();
}

Button::~Button()
{
	delete background;
	if (border)
		delete border;
}

void Button::Update()
{
	Transform::Update();

	// Sync background transform with button transform
	background->translation = translation;
	background->scale = scale;
	background->rotation = rotation;
	background->Update();

	// Sync border transform if textbox style
	if (hasTextboxStyle && border)
	{
		border->translation = translation;
		border->scale = scale;
		border->rotation = rotation;
		border->Update();
	}

	// Check hover state
	isHovered = IsMouseOver();

	// Check click state
	isClicked = false;
	bool isPressed = KEY_PRESS(VK_LBUTTON);

	if (isHovered)
	{
		if (isPressed)
		{
			background->SetColor(clickColor);
			if (hasTextboxStyle && border)
				border->SetColor(borderHoverColor);
			wasPressed = true;
		}
		else
		{
			background->SetColor(hoverColor);
			if (hasTextboxStyle && border)
				border->SetColor(borderHoverColor);

			// Click detected: was pressed and now released while hovering
			if (wasPressed)
			{
				isClicked = true;
				if (onClick)
				{
					onClick();
				}
			}
			wasPressed = false;
		}
	}
	else
	{
		background->SetColor(normalColor);
		if (hasTextboxStyle && border)
			border->SetColor(borderColor);
		wasPressed = false;
	}
}

void Button::Render()
{
	// Render border first (behind), then background (in front)
	if (hasTextboxStyle && border)
		border->Render();

	background->Render();
}

void Button::PostRender()
{
	// Calculate text position (centered in button)
	Vector2 scaledSize = { size.x * scale.x, size.y * scale.y };
	Vector2 textPos = {
		translation.x - scaledSize.x * 0.5f,
		WIN_HEIGHT - translation.y - scaledSize.y * 0.5f
	};

	// Use hover font if hovered and hover font is set
	string currentFont = (isHovered && !hoverFontKey.empty()) ? hoverFontKey : fontKey;

	FONT->RenderText(text, currentFont, textPos, scaledSize);
}

bool Button::IsMouseOver()
{
	Vector2 scaledSize = { size.x * scale.x, size.y * scale.y };

	float left = translation.x - scaledSize.x * 0.5f;
	float right = translation.x + scaledSize.x * 0.5f;
	float bottom = translation.y - scaledSize.y * 0.5f;
	float top = translation.y + scaledSize.y * 0.5f;

	return mousePos.x >= left && mousePos.x <= right &&
		   mousePos.y >= bottom && mousePos.y <= top;
}
