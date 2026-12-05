#ifndef BUTTON_H
#define BUTTON_H

#include "../widget.h"
#include <functional>

class Button : public Widget
{
public:
    enum class ButtonState
    {
        clicked,
        unclicked,
        focused,
        disabled
    };

    Button(WidgetDesc const & desc, UIWindow & owner);

    void setCallback(std::function<void(void)> click_callback) { m_click_callback = click_callback; }

private:
    void subClassFillTextBuffer(ColorMap::ColoredTextBuffers & text) const override;
    void subClassUpdate(double time, bool check_cursor) override;

    RegionDataOfUITexture const * getRegionFromState(ButtonState state) const;

protected:
    std::string               m_caption;
    std::function<void(void)> m_click_callback;
    ButtonState               m_state      = ButtonState::unclicked;
    glm::vec4                 m_text_color = ColorMap::black;
};

#endif
