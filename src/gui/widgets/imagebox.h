#ifndef IMAGEBOX_H
#define IMAGEBOX_H

#include "../widget.h"
#include "../../utils/controller.h"

class ImageBox : public Widget
{
public:
    enum class ImageBoxType
    {
        StaticImage,
        RenderCanvas,
        AnimatedImage
    };

    ImageBox(WidgetDesc const & desc, UIWindow & owner);
    ~ImageBox() override;

    void           setTextureState(TextureState tex_state) { std::swap(tex_state, m_texture_state); }
    TextureState * getTextureState() { return &m_texture_state; }

    double getAnimationTme(double app_time) const;

private:
    RendererBase const *      m_state_creator = nullptr;
    TextureState              m_texture_state;
    std::vector<TextureState> m_state_sequence;
    ImageBoxType              m_type = ImageBox::ImageBoxType::StaticImage;
    Controller                m_controller;
    std::vector<std::string>  m_file_list;

    void subClassFillTexturedQuads(
        std::vector<std::pair<VertexBuffer, TextureState const *>> & textured_quads) const override;
    void subClassUpdate(double time, bool check_cursor) override;   // update image for animated texture
    bool subClassRenderInit(RendererBase & render) override;
};

#endif   // IMAGEBOX_H
