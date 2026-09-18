#include "imagebox.h"
#include "../ui.h"

ImageBox::ImageBox(WidgetDesc const & desc, UIWindow & owner)
    : Widget(desc, owner)
{}

void ImageBox::subClassFillTexturedQuads(
    std::vector<std::pair<VertexBuffer, Texture const *>> & textured_quads) const
{
    float x0 = m_pos.x;
    float y0 = m_pos.y;
    float x1 = m_pos.x + m_rect.m_size.x;
    float y1 = m_pos.y + m_rect.m_size.y;
    float s0 = 0.f;
    float t0 = 0.f;
    float s1 = 1.f;
    float t1 = 1.f;

    auto & pair = UI::GetOrCreateTexQuadPair(textured_quads);

    Add2DRectangle(pair.first, x0, y0, x1, y1, s0, t0, s1, t1);
    pair.second = &m_texture;

    textured_quads.push_back(pair);
}

void ImageBox::subClassUpdate(float time, bool check_cursor) {}
