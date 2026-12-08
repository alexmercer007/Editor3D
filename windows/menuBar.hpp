
#pragma once

#include <d2d1.h>
#include <dwrite.h>
#include <wrl/client.h>

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")


namespace UI {

	namespace MenuBar{
	
		class menuBar {

		public:

			HRESULT setCreateMenuBar(

				ID2D1Factory* d2dFactory,
				ID2D1HwndRenderTarget** d2d1_pRenderTarget,
				HWND hwnd,
				D2D1_SIZE_U size,
				ID2D1SolidColorBrush** brush);


			HRESULT drawMenuBar(

				ID2D1HwndRenderTarget* d2d1_pRenderTarget,
				ID2D1SolidColorBrush* brush
			);


		};

		namespace ManagerButton {}
	
	}
};