#include "imagebox.h"
#include "../ui.h"
#include "../../render/renderer.h"

ImageBox::ImageBox(WidgetDesc const & desc, UIWindow & owner)
    : Widget(desc, owner)
{
    m_texture_state.m_type        = TextureState::Type::TEXTURE_2D;
    m_texture_state.m_format      = TextureState::Format::R8G8B8A8;
    m_texture_state.m_width       = desc.canvas_size.x;
    m_texture_state.m_height      = desc.canvas_size.y;
    m_texture_state.m_gen_mips    = false;
    m_texture_state.m_sampler.max = TextureState::Filter::LINEAR;
    m_texture_state.m_sampler.min = TextureState::Filter::LINEAR;
    m_texture_state.m_sampler.r   = TextureState::Wrap::CLAMP_TO_EDGE;
    m_texture_state.m_sampler.s   = TextureState::Wrap::CLAMP_TO_EDGE;
    m_texture_state.m_sampler.t   = TextureState::Wrap::CLAMP_TO_EDGE;

    m_controller.min_time    = 0.;
    m_controller.max_time    = desc.animation_duration;
    m_controller.repeat_type = desc.animation_type;
}

ImageBox::~ImageBox()
{
    if(m_state_creator != nullptr)
    {
        m_state_creator->destroyTexture(m_texture_state);
    }
}

bool ImageBox::loadImageDataFromFile(BaseFile const & file, RendererBase const & render)
{
    Texture tex;

    if(!tex.loadImageDataFromFile(file, render))
        return false;

    m_texture_state = tex.texture_state;
    m_state_creator = &render;

    return true;
}

void ImageBox::subClassFillTexturedQuads(
    std::vector<std::pair<VertexBuffer, TextureState const *>> & textured_quads) const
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
    pair.second = &m_texture_state;
}

void ImageBox::subClassUpdate(double time, bool check_cursor) {}

bool ImageBox::subClassRenderInit(RendererBase & render)
{
    m_state_creator = &render;
    render.createTexture(m_texture_state, true);

    return m_texture_state.m_render_id != 0;
}
