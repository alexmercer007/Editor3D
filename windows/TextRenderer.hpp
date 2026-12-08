
#pragma once

#include <string>
#include <d2d1.h>
#include <dwrite.h>

#pragma comment(lib, "Dwrite.lib")

namespace UI {

	namespace MenuBar {

		namespace Button {

			class TextRenderer {

			private:

				IDWriteFactory* m_pFactory = nullptr;
				IDWriteTextFormat* m_pTextFormat = nullptr;
				IDWriteTextLayout* m_pTextLayout = nullptr;
				ID2D1SolidColorBrush* m_pTextColorBrush = nullptr;


			public:

				bool Initialize();

				bool SetText(

					ID2D1HwndRenderTarget* d2dRenderTarget,
					const std::wstring& text,
					float maxWidth,
					float maxHeight,
					float x,
					float y, 
					D2D1_COLOR_F color);

					void ShutDown();
				
				};
			
		}

	}
};