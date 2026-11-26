#ifndef IMAGEBOX_H
#define IMAGEBOX_H

#include "../widget.h"

class ImageBox : public Widget
{
public:
    ImageBox(WidgetDesc const & desc, UIWindow & owner);

    void           setTextureState(TextureState tex_state) { std::swap(tex_state, m_texture_state); }
    TextureState * getTextureState() { return &m_texture_state; }

private:
    TextureState m_texture_state;

    void subClassFillTexturedQuads(
        std::vector<std::pair<VertexBuffer, TextureState const *>> & textured_quads) const override;
    void subClassUpdate(float time, bool check_cursor) override;
    bool subClassRenderInit(RendererBase & render) override;
};

#endif   // IMAGEBOX_H
