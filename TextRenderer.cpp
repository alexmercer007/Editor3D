

#include "TextRenderer.hpp"



bool UI::MenuBar::Button::TextRenderer::Initialize() {


    HRESULT FactoryHr = DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&m_pFactory)
    );

    if (FAILED(FactoryHr)) {

        return false;
    }


    HRESULT TextFormatHr = m_pFactory->CreateTextFormat(

        L"Arial",
        nullptr,
        DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL,
        16.0f,
        L"es-ES",
        &m_pTextFormat
    );


    if (FAILED(TextFormatHr)) {

        m_pFactory->Release();
        m_pFactory = nullptr;

        return false;

    }

        return true;

}

bool UI::MenuBar::Button::TextRenderer::SetText( 
    
    ID2D1HwndRenderTarget* d2dRenderTarget, 
    const std::wstring& text, 
    float maxWidth, 
    float maxHeight,
    float x,
    float y,
    D2D1_COLOR_F color) {

    if (m_pFactory == nullptr ||
        m_pTextFormat == nullptr ||
        d2dRenderTarget == nullptr)
    {
        return false;
    }


    HRESULT TextLayoutHr = m_pFactory->CreateTextLayout(

        text.c_str(),
        static_cast<UINT32>(text.length()),
        m_pTextFormat,
        maxWidth,
        maxHeight,
        &m_pTextLayout
    );

    if (FAILED(TextLayoutHr) || m_pTextFormat == nullptr) {
        return false;
    }


    HRESULT BrushHr = d2dRenderTarget->CreateSolidColorBrush(
        D2D1_COLOR_F{ 0.0f, 0.0f, 0.0f, 1.0f },
        &m_pTextColorBrush
    );

    if (FAILED(BrushHr)) {
        return false;
    }

    m_pTextColorBrush->SetColor(color);

    d2dRenderTarget->DrawTextLayout(
        D2D1_POINT_2F{ x, y },
        m_pTextLayout,
        m_pTextColorBrush
    );

    return true;

}

void UI::MenuBar::Button::TextRenderer::ShutDown() {

    if (m_pTextLayout)
    {
        m_pTextLayout->Release();
        m_pTextLayout = nullptr;
    }

    if (m_pTextFormat)
    {
        m_pTextFormat->Release();
        m_pTextFormat = nullptr;
    }

    if (m_pTextColorBrush)
    {
        m_pTextColorBrush->Release();
        m_pTextColorBrush = nullptr;
    }

    if (m_pFactory)
    {
        m_pFactory->Release();
        m_pFactory = nullptr;
    }

}