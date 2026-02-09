/*

    Copyright 2026 Sergey Naumenkov

    File: Panel.h
    Description: Base widget for all ui controls
    Note: *null*

    Date: 08/02/2026

*/

// include once here.
// All widgets *must* include Panel.h
#include "IRender.h"

#include "Vector2.h"
#include "Color.h"

class Panel
{
public:
	Panel();
	~Panel();

    // Render widget
    virtual void Render();

    // Set new position for widget
    virtual void SetPosition(Vector2Pos newPosition);

    // Set new size for widget
    virtual void SetSize(Vector2Size newSize);

    // Set color for widget
    virtual void SetColor(Color clr);

    // Get position for widget
    virtual Vector2Pos GetPosition();

    // Get size for widget
    virtual Vector2Size GetSize();
    
    // Get Color for widget
    virtual Color GetColor();

protected:

private:
    Vector2Pos mRelativePosition;
    Vector2Size mSize;
    Color mColor;
};