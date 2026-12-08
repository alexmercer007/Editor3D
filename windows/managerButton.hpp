

#pragma once

#include <d2d1.h>
#include <dwrite.h>
#include <wrl/client.h>

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")


namespace UI {

	namespace MenuBar {

		namespace Button {

			namespace ManagerButton {

				class ManagerBotton {

				public:

					void getButton(
						
						ID2D1HwndRenderTarget* d2dRenderTarget,
						ID2D1SolidColorBrush* brush);

				};


			}

		}

	}
};

