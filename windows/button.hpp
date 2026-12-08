
#pragma once

#include <d2d1.h>
#include <dwrite.h>
#include <wrl/client.h>

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")


namespace UI {

	namespace MenuBar {

			namespace Button {


				class Button {

				public:

					HRESULT setCreateButton(

						ID2D1HwndRenderTarget* d2dRenderTarget,
						ID2D1SolidColorBrush* brush,

						D2D1_COLOR_F color,
						D2D1_RECT_F rect);

				};

				namespace ManagerButton {}


		}

	}
};

