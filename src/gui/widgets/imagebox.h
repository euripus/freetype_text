#ifndef IMAGEBOX_H
#define IMAGEBOX_H

#include "../widget.h"
#include "../../utils/controller.h"

class ImageBox : public Widget
{
public:
    ImageBox(WidgetDesc const & desc, UIWindow & owner);
    ~ImageBox() override;

    void           setTextureState(TextureState tex_state) { std::swap(tex_state, m_texture_state); }
    TextureState * getTextureState() { return &m_texture_state; }

    bool loadImageDataFromFile(BaseFile const & file, RendererBase const & render);

private:
    TextureState         m_texture_state;
    RendererBase const * m_state_creator = nullptr;

    std::vector<TextureState> m_state_sequence;
    bool                      m_is_animated = false;
    Controller                m_controller;

    void subClassFillTexturedQuads(
        std::vector<std::pair<VertexBuffer, TextureState const *>> & textured_quads) const override;
    void subClassUpdate(double time, bool check_cursor) override;   // update image for animated texture
    bool subClassRenderInit(RendererBase & render) override;
};

#endif   // IMAGEBOX_H
