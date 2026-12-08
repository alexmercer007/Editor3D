

#include "button.hpp"



HRESULT UI::MenuBar::Button::Button::setCreateButton(

	ID2D1HwndRenderTarget* d2dRenderTarget,
	ID2D1SolidColorBrush* brush,
	D2D1_COLOR_F color,
	D2D1_RECT_F rect) {



	if (d2dRenderTarget == nullptr || brush == nullptr){

		return E_POINTER;

      }

	brush->SetColor(color);



	D2D1_ROUNDED_RECT roundedRect{
		rect,
		8.0f,
		8.0f
	};

	d2dRenderTarget->FillRoundedRectangle(
		roundedRect,
		brush
	);


	return S_OK;

};