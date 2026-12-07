// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>

#include "lingmo/graphics/canvas.h"
#include "lingmo/graphics/controls.h"
#include "lingmo/graphics/style_context.h"

namespace render = Lingmo::render;

namespace {

const char *const kTheme = R"theme(
:root {
    --background: #ffffff;
    --text: #000000;
    --highlight: #ff0000;
    --border: #808080;
    --field-background: #ffffff;
    --font-size: 14px;
    --radius-medium: 8px;
}

Button {
    background-color: #3366ff;
    color: var(--text);
    border-radius: var(--radius-medium);
}

Button:hover {
    background-color: #33cc66;
}

Switch {
    background-color: transparent;
}

CheckBox {
    background-color: var(--field-background);
}
)theme";

std::uint8_t red(std::uint32_t argb)
{
    return std::uint8_t(argb >> 16);
}

std::uint8_t green(std::uint32_t argb)
{
    return std::uint8_t(argb >> 8);
}

std::uint8_t blue(std::uint32_t argb)
{
    return std::uint8_t(argb);
}

} // namespace

TEST(ReferenceWidgetTest, ButtonPaintsItsCssBackground)
{
    const auto parsed = render::StyleSheet::parse(kTheme);
    ASSERT_TRUE(parsed.ok());
    const render::StyleContext context(parsed.sheet);

    render::Canvas canvas(200, 100, 2);
    canvas.clear(render::Color {0xFF, 0xFF, 0xFF});

    render::Button button;
    button.setText("Save");
    button.setBounds({20, 20, 120, 40});
    button.setContext(&context);
    button.paint(canvas);

    const render::Image image = canvas.image();
    const std::uint32_t center = image.pixel(30, 30);
    EXPECT_NEAR(0x33, red(center), 2);
    EXPECT_NEAR(0x66, green(center), 2);
    EXPECT_NEAR(0xFF, blue(center), 2);
}

TEST(ReferenceWidgetTest, HoverStateResolvesANewStyle)
{
    const auto parsed = render::StyleSheet::parse(kTheme);
    ASSERT_TRUE(parsed.ok());
    const render::StyleContext context(parsed.sheet);

    render::Button button;
    button.setBounds({0, 0, 100, 40});
    button.setContext(&context);
    EXPECT_EQ(render::Color::parse("#3366ff")->argb(), button.style().background_color->argb());

    button.setState("hover", true);
    EXPECT_EQ(render::Color::parse("#33cc66")->argb(), button.style().background_color->argb());
}

TEST(ReferenceWidgetTest, CheckedSwitchUsesTheThemeHighlight)
{
    const auto parsed = render::StyleSheet::parse(kTheme);
    ASSERT_TRUE(parsed.ok());
    const render::StyleContext context(parsed.sheet);

    render::Canvas canvas(120, 60, 2);
    canvas.clear(render::Color {0xFF, 0xFF, 0xFF});

    render::Switch toggle;
    toggle.setBounds({10, 15, 60, 24});
    toggle.setState("checked", true);
    toggle.setContext(&context);
    toggle.paint(canvas);

    const render::Image image = canvas.image();
    const std::uint32_t track = image.pixel(20, 27);
    EXPECT_NEAR(0xFF, red(track), 2);
    EXPECT_NEAR(0x00, green(track), 2);
    EXPECT_NEAR(0x00, blue(track), 2);
}

TEST(ReferenceWidgetTest, TextIsMeasuredWithTheRequestedSize)
{
    render::Canvas canvas(320, 80, 1);
    const double small = canvas.measureText("lingmo-graphics", 12);
    const double large = canvas.measureText("lingmo-graphics", 24);
    EXPECT_GT(large, small);
}
