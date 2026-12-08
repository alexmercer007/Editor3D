  

#include "TextRenderer.hpp"
#include "button.hpp"
#include "managerButton.hpp"





void UI::MenuBar::Button::ManagerButton::ManagerBotton::getButton(
	
	ID2D1HwndRenderTarget* d2dRenderTarget,
	ID2D1SolidColorBrush* brush){


	// Dibujar bot?n y Texto "File"
	UI::MenuBar::Button::Button buton1;

	 buton1.setCreateButton(
		d2dRenderTarget,
		brush,
		D2D1_COLOR_F{ 122.0f / 255, 120.0f / 255, 99.0f / 255, 1.0f },
		D2D1_RECT_F{ 5.0f, 5.0f, 55.0f, 20.0f });

	 UI::MenuBar::Button::TextRenderer textFile;

	 textFile.Initialize();
	 textFile.SetText(
	 
		 d2dRenderTarget,
		 L"File",
		 35,
		 1, 
		 15.0f,
		 2.5f,
		 D2D1_COLOR_F{ 0.0f /255, 0.0f / 255, 0.0f / 255, 1.0f });

	 textFile.ShutDown();



	// Dibujar bot?n "Editar"
	UI::MenuBar::Button::Button buton2;

	 buton2.setCreateButton(
		d2dRenderTarget,
		brush,
		D2D1_COLOR_F{ 102.0f / 255, 99.0f / 255, 99.0f / 255, 1.0f },
		D2D1_RECT_F{ 65.0f, 5.0f, 120.0f, 20.0f });


	 UI::MenuBar::Button::TextRenderer textEditar;

	 textEditar.Initialize();
	 textEditar.SetText(

		 d2dRenderTarget,
		 L"Edit",
		 35,
		 1,
		 75.0f,
		 2.5f,
		 D2D1_COLOR_F{ 0.0f / 255, 0.0f / 255, 0.0f / 255, 1.0f });

	 textEditar.ShutDown();

}
