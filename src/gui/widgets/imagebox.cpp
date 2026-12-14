#include "imagebox.h"
#include "../ui.h"
#include "../../render/renderer.h"

ImageBox::ImageBox(WidgetDesc const & desc, UIWindow & owner)
    : Widget(desc, owner)
{
    if(auto const file_list_num = desc.file_list.size(); file_list_num == 0)
        m_type = ImageBoxType::RenderCanvas;
    else if(file_list_num == 1)
        m_type = ImageBoxType::StaticImage;
    else if(file_list_num >= 2)
        m_type = ImageBoxType::AnimatedImage;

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

    m_file_list = desc.file_list;
}

ImageBox::~ImageBox()
{
    if(m_state_creator != nullptr)
    {
        if(m_type != ImageBoxType::AnimatedImage)
        {
            if(m_texture_state.m_render_id != 0)
                m_state_creator->destroyTexture(m_texture_state);
        }
        else
        {
            for(auto & cur_state: m_state_sequence)
            {
                if(cur_state.m_render_id != 0)
                    m_state_creator->destroyTexture(cur_state);
            }
        }
    }
}

double ImageBox::getAnimationTme(double app_time) const
{
    assert(m_type != ImageBox::ImageBoxType::StaticImage);

    return m_controller.getControlTime(app_time);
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

void ImageBox::subClassUpdate(double time, bool check_cursor)
{
    if(m_type == ImageBox::ImageBoxType::AnimatedImage)
    {
        auto anim_time         = getAnimationTme(time);
        auto interval_duration = m_controller.max_time / m_state_sequence.size();

        size_t i = static_cast<size_t>(anim_time / interval_duration);

        m_texture_state = m_state_sequence[i];
    }
}

bool ImageBox::subClassRenderInit(RendererBase & render)
{
    m_state_creator = &render;
    auto fs         = m_owner.getOwner().m_fsys;

    switch(m_type)
    {
        case ImageBoxType::RenderCanvas:
        {
            render.createTexture(m_texture_state, true);
            return m_texture_state.m_render_id != 0;
        }
        case ImageBoxType::StaticImage:
        {
            assert(m_file_list.size() == 1);

            if(auto file = fs.getFile(m_file_list[0]); file)
            {
                Texture tex;

                if(tex.loadImageDataFromFile(*file, render))
                {
                    m_texture_state = tex.texture_state;
                    return true;
                }
            }

            return false;
        }
        case ImageBoxType::AnimatedImage:
        {
            assert(m_file_list.size() >= 2);

            for(auto const & file_name: m_file_list)
            {
                if(auto file = fs.getFile(file_name); file)
                {
                    Texture tex;

                    if(!tex.loadImageDataFromFile(*file, render))
                    {
                        return false;
                    }

                    m_state_sequence.push_back(tex.texture_state);
                }
            }

            return true;
        }
    }

    return false;
}
