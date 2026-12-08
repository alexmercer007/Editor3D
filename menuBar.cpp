

#include "menuBar.hpp"
#include "button.hpp"
#include "managerButton.hpp"

#include <d3d11.h>


HRESULT UI::MenuBar::menuBar::setCreateMenuBar( 

	ID2D1Factory* d2dFactory, 
	ID2D1HwndRenderTarget** d2d1_pRenderTarget,
	HWND hwnd,
	D2D1_SIZE_U size,
	ID2D1SolidColorBrush** brush) { 
	
	


	HRESULT HrFactory = d2dFactory->CreateHwndRenderTarget(

		D2D1_RENDER_TARGET_PROPERTIES{

			D2D1_RENDER_TARGET_TYPE_DEFAULT,

			D2D1_PIXEL_FORMAT{
				DXGI_FORMAT_UNKNOWN,
				D2D1_ALPHA_MODE_UNKNOWN
			},
			96.0f,
			96.0f,
			D2D1_RENDER_TARGET_USAGE_NONE,
			D2D1_FEATURE_LEVEL_DEFAULT
		},

		D2D1_HWND_RENDER_TARGET_PROPERTIES{
	    hwnd,
		size,
		D2D1_PRESENT_OPTIONS_NONE
		},

		d2d1_pRenderTarget);



	   if (FAILED(HrFactory)) {

		   MessageBox(

			   hwnd,
			   L"Error al crear CreateHwndRenderTarget corrija el error de codigo",
			   L"Error",
			   MB_ICONERROR);

		   return HrFactory;

	   };



	 HRESULT HrBrush = (*d2d1_pRenderTarget)->CreateSolidColorBrush(

		D2D1_COLOR_F{ 
			
			69.0f / 255,  
	        69.0f / 255, 
	        69.0f / 255,  
	        1.0f    },

		brush);



	 if (FAILED(HrBrush))
	 {
		 MessageBoxW(
			 hwnd,
			 L"Error al crear el pincel de Direct2D.",
			 L"Error",
			 MB_OK | MB_ICONERROR
		 );

		 return HrBrush;
	 }




	return S_OK;

};






HRESULT UI::MenuBar::menuBar::drawMenuBar(

	ID2D1HwndRenderTarget* d2dRenderTarget,
	ID2D1SolidColorBrush* brush)
{
	

	if (d2dRenderTarget == nullptr || brush == nullptr)
		return E_POINTER;

	d2dRenderTarget->BeginDraw();

	D2D1_ROUNDED_RECT roundedRect{
		D2D1_RECT_F{0.0f, 0.0f, 1800.0f, 25.0f},
		0.0f,
		0.0f
	};

	d2dRenderTarget->FillRoundedRectangle(
		roundedRect,
		brush
	);


	UI::MenuBar::Button::ManagerButton::ManagerBotton button;

	button.getButton(d2dRenderTarget, brush);



	

	return d2dRenderTarget->EndDraw();
}