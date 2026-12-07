// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>

#include <fstream>
#include <sstream>
#include <string>

#include "lingmo/graphics/color.h"
#include "lingmo/graphics/length.h"
#include "lingmo/graphics/resolver.h"
#include "lingmo/graphics/style_sheet.h"
#include "lingmo/graphics/theme.h"

namespace render = Lingmo::render;

namespace
{

const char* const kTheme = R"theme(
/* A small theme used by the tests. */
:root {
    --background: #ffffff;
    --accent: #3366ff;
    --radius: 10px;
    --font-size: 14px;
}

:root.dark {
    --background: #101112;
}

Button {
    background-color: var(--background);
    border-radius: var(--radius);
    color: #000000;
}

Button:hover {
    background-color: #ff0000;
}

.primary {
    background-color: #00ff00;
}

#save {
    background-color: #0000ff;
}

Button.primary:disabled {
    color: var(--missing, #abcdef);
}

.first {
    color: #111111;
}

.second {
    color: #222222;
}
)theme";

render::StyleNode
button()
{
    render::StyleNode node;
    node.type = "Button";
    return node;
}

}  // namespace

TEST( StyleSheetTest, ParsesRulesCommentsAndDeclarations )
{
    const render::ParseResult parsed = render::StyleSheet::parse( kTheme );
    ASSERT_TRUE( parsed.ok() ) << parsed.errors.front().message;
    EXPECT_EQ( 9u, parsed.sheet.rules().size() );
    EXPECT_EQ( 4u, parsed.sheet.rules()[ 0 ].declarations.size() );
    EXPECT_EQ( "--background", parsed.sheet.rules()[ 0 ].declarations[ 0 ].property );
    EXPECT_EQ( "#ffffff", parsed.sheet.rules()[ 0 ].declarations[ 0 ].value );
}

TEST( StyleSheetTest, ReportsErrorsAndKeepsGoodRules )
{
    const render::ParseResult parsed = render::StyleSheet::parse( "Button { color: }\n"
                                                                  "@media screen { Button { color: #fff; } }\n"
                                                                  "Label { color: #123456; }\n" );
    EXPECT_FALSE( parsed.ok() );
    ASSERT_EQ( 1u, parsed.sheet.rules().size() );
    EXPECT_EQ( "Label", parsed.sheet.rules()[ 0 ].selectors[ 0 ].type() );
}

TEST( StyleSheetTest, RejectsCombinatorsAndAttributeSelectors )
{
    const render::ParseResult parsed = render::StyleSheet::parse( "Button Label { color: #fff; }\n"
                                                                  "Button[disabled] { color: #fff; }\n" );
    EXPECT_FALSE( parsed.ok() );
    EXPECT_TRUE( parsed.sheet.empty() );
}

TEST( SelectorTest, SpecificityAndStates )
{
    const auto selector = render::Selector::parse( "Button.primary#save:hover" );
    ASSERT_TRUE( selector );
    EXPECT_EQ( 121, selector->specificity() );

    render::StyleNode node;
    node.type = "Button";
    node.id = "save";
    node.classes = { "primary" };
    node.states = { "hover" };
    EXPECT_TRUE( selector->matches( node ) );

    node.states.clear();
    EXPECT_FALSE( selector->matches( node ) );
}

TEST( ResolverTest, CascadesBySpecificityAndSourceOrder )
{
    const render::ParseResult parsed = render::StyleSheet::parse( kTheme );
    ASSERT_TRUE( parsed.ok() );
    const render::StyleResolver resolver( parsed.sheet, render::StyleNode::root() );

    const auto plain = resolver.compute( button() );
    ASSERT_TRUE( plain.background_color );
    EXPECT_EQ( render::Color::parse( "#ffffff" )->argb(), plain.background_color->argb() );
    ASSERT_TRUE( plain.border_radius );
    EXPECT_DOUBLE_EQ( 10, plain.border_radius->value );

    auto hovered = button();
    hovered.states = { "hover" };
    EXPECT_EQ( render::Color::parse( "#ff0000" )->argb(), resolver.compute( hovered ).background_color->argb() );

    auto primary = button();
    primary.classes = { "primary" };
    EXPECT_EQ( render::Color::parse( "#00ff00" )->argb(), resolver.compute( primary ).background_color->argb() );

    auto saved = primary;
    saved.id = "save";
    EXPECT_EQ( render::Color::parse( "#0000ff" )->argb(), resolver.compute( saved ).background_color->argb() );

    render::StyleNode both;
    both.classes = { "first", "second" };
    EXPECT_EQ( render::Color::parse( "#222222" )->argb(), resolver.compute( both ).color->argb() );
}

TEST( ResolverTest, VariablesFallBackAndDarkRoot )
{
    const render::ParseResult parsed = render::StyleSheet::parse( kTheme );
    ASSERT_TRUE( parsed.ok() );

    const render::StyleResolver light( parsed.sheet, render::StyleNode::root( false ) );
    EXPECT_EQ( "#ffffff", light.variable( "--background" ) );

    const render::StyleResolver dark( parsed.sheet, render::StyleNode::root( true ) );
    EXPECT_EQ( "#101112", dark.variable( "--background" ) );

    render::StyleNode disabled;
    disabled.type = "Button";
    disabled.classes = { "primary" };
    disabled.states = { "disabled" };
    const auto style = dark.compute( disabled );
    ASSERT_TRUE( style.color );
    EXPECT_EQ( render::Color::parse( "#abcdef" )->argb(), style.color->argb() );
}

TEST( ResolverTest, VariableCyclesDoNotLoop )
{
    const auto parsed = render::StyleSheet::parse( ":root { --a: var(--b); --b: var(--a); }\n" );
    ASSERT_TRUE( parsed.ok() );
    const render::StyleResolver resolver( parsed.sheet, render::StyleNode::root() );
    EXPECT_TRUE( resolver.variable( "--a" ).has_value() );
    EXPECT_TRUE( resolver.variable( "--b" ).has_value() );
}

TEST( ThemeTest, ProvidesTypedAccess )
{
    const auto parsed = render::StyleSheet::parse( kTheme );
    ASSERT_TRUE( parsed.ok() );

    const render::Theme theme = render::Theme::fromStyleSheet( parsed.sheet, true );
    EXPECT_EQ( render::Color::parse( "#101112" )->argb(), theme.color( "--background" )->argb() );
    EXPECT_DOUBLE_EQ( 10, theme.length( "--radius" )->value );
    EXPECT_DOUBLE_EQ( 14, theme.length( "--font-size" )->value );
    EXPECT_FALSE( theme.color( "--unknown" ) );
}

TEST( StyleSheetTest, EnforcesInputLimits )
{
    render::ParseOptions options;
    options.maxInputSize = 8;
    auto parsed = render::StyleSheet::parse( "Button { color: #fff; }", options );
    ASSERT_FALSE( parsed.ok() );
    EXPECT_EQ( render::ParseErrorCode::InputTooLarge, parsed.errors.front().code );

    options = { };
    options.maxRules = 1;
    parsed = render::StyleSheet::parse( "A { color: #fff; }\nB { color: #fff; }\n", options );
    ASSERT_FALSE( parsed.ok() );
    EXPECT_EQ( render::ParseErrorCode::TooManyRules, parsed.errors.front().code );

    options = { };
    options.maxDeclarations = 1;
    parsed = render::StyleSheet::parse( "A { color: #fff; background-color: #000; }\n", options );
    ASSERT_FALSE( parsed.ok() );
    EXPECT_EQ( render::ParseErrorCode::TooManyDeclarations, parsed.errors.front().code );
}

TEST( StyleSheetTest, ReportsMachineReadableErrorCodes )
{
    auto parsed = render::StyleSheet::parse( "@media screen { A { color: #fff; } }\n" );
    ASSERT_FALSE( parsed.ok() );
    EXPECT_EQ( render::ParseErrorCode::UnsupportedAtRule, parsed.errors.front().code );

    parsed = render::StyleSheet::parse( "Button Label { color: #fff; }\n" );
    ASSERT_FALSE( parsed.ok() );
    EXPECT_EQ( render::ParseErrorCode::UnsupportedSelector, parsed.errors.front().code );
}

TEST( ResolverTest, InheritsCustomPropertiesFromAncestors )
{
    const auto parsed = render::StyleSheet::parse( ":root { --base: #112233; }\n"
                                                   ".card { --ink: #445566; }\n"
                                                   "Label { color: var(--ink, var(--base)); }\n"
                                                   "Button { color: var(--base); }\n" );
    ASSERT_TRUE( parsed.ok() );
    const render::StyleResolver resolver( parsed.sheet, render::StyleNode::root() );

    render::StyleNode card;
    card.type = "Panel";
    card.classes = { "card" };

    render::StyleNode label;
    label.type = "Label";
    label.parent = &card;
    EXPECT_EQ( render::Color::parse( "#445566" )->argb(), resolver.compute( label ).color->argb() );

    render::StyleNode button;
    button.type = "Button";
    button.parent = &card;
    EXPECT_EQ( render::Color::parse( "#112233" )->argb(), resolver.compute( button ).color->argb() );
}

TEST( ValueTest, ParsesNamedColours )
{
    EXPECT_EQ( render::Color::parse( "red" )->argb(), render::Color::parse( "#ff0000" )->argb() );
    EXPECT_EQ( render::Color::parse( "white" )->argb(), render::Color::parse( "#ffffff" )->argb() );
    EXPECT_FALSE( render::Color::parse( "not-a-colour" ) );
}

TEST( ValueTest, ParsesColoursAndLengths )
{
    EXPECT_EQ( render::Color::parse( "#abc" )->argb(), render::Color::parse( "rgb(170, 187, 204)" )->argb() );
    EXPECT_EQ( 0x80FFFFFFu, render::Color::parse( "#ffffff80" )->argb() );
    EXPECT_FALSE( render::Color::parse( "#12" ) );

    EXPECT_DOUBLE_EQ( 12, render::Length::parse( "12px" )->value );
    EXPECT_EQ( render::Length::Unit::Percent, render::Length::parse( "50%" )->unit );
    EXPECT_FALSE( render::Length::parse( "12pt" ) );
}

TEST( StyleSheetTest, IgnoresCommentsBetweenDeclarations )
{
    const auto parsed = render::StyleSheet::parse( ":root { --a: #fff; /* note */ --b: #000; }\n" );
    ASSERT_TRUE( parsed.ok() );
    ASSERT_EQ( 1u, parsed.sheet.rules().size() );
    EXPECT_EQ( 2u, parsed.sheet.rules()[ 0 ].declarations.size() );
}

TEST( StyleSheetTest, CustomPropertyNamesKeepTheirCase )
{
    const auto parsed
        = render::StyleSheet::parse( ":root { --ColorBrand: #123456; }\nButton { color: var(--ColorBrand); }\n" );
    ASSERT_TRUE( parsed.ok() );
    const render::StyleResolver resolver( parsed.sheet, render::StyleNode::root() );
    EXPECT_EQ( "#123456", resolver.variable( "--ColorBrand" ) );
    EXPECT_FALSE( resolver.variable( "--colorbrand" ) );

    render::StyleNode button;
    button.type = "Button";
    EXPECT_EQ( render::Color::parse( "#123456" )->argb(), resolver.compute( button ).color->argb() );
}

TEST( FluentThemeTest, MapsTokensToReferenceWidgets )
{
    std::ifstream file( std::string( LINGMO_GRAPHICS_THEME_DIR ) + "/fluent.css" );
    ASSERT_TRUE( file ) << "Cannot open the Fluent theme";
    std::ostringstream buffer;
    buffer << file.rdbuf();

    const auto parsed = render::StyleSheet::parse( buffer.str() );
    ASSERT_TRUE( parsed.ok() ) << parsed.errors.front().message;

    const render::StyleResolver light( parsed.sheet, render::StyleNode::root( false ) );
    render::StyleNode primary;
    primary.type = "Button";
    primary.classes = { "primary" };
    const auto primaryStyle = light.compute( primary );
    ASSERT_TRUE( primaryStyle.background_color );
    EXPECT_EQ( render::Color::parse( "#0078d4" )->argb(), primaryStyle.background_color->argb() );
    ASSERT_TRUE( primaryStyle.border_radius );
    EXPECT_DOUBLE_EQ( 4, primaryStyle.border_radius->value );

    const render::StyleResolver dark( parsed.sheet, render::StyleNode::root( true ) );
    EXPECT_EQ( render::Color::parse( "#106ebe" )->argb(), dark.compute( primary ).background_color->argb() );

    render::StyleNode field;
    field.type = "TextField";
    field.states = { "focus" };
    const auto fieldStyle = light.compute( field );
    ASSERT_TRUE( fieldStyle.border_width );
    ASSERT_TRUE( fieldStyle.border_color );
    EXPECT_DOUBLE_EQ( 2, *fieldStyle.border_width );
    EXPECT_EQ( render::Color::parse( "#0078d4" )->argb(), fieldStyle.border_color->argb() );

    const render::Theme lightTheme = render::Theme::fromStyleSheet( parsed.sheet, false );
    const render::Theme darkTheme = render::Theme::fromStyleSheet( parsed.sheet, true );
    EXPECT_EQ( render::Color::parse( "#ffffff" )->argb(), lightTheme.color( "--colorNeutralBackground1" )->argb() );
    EXPECT_EQ( render::Color::parse( "#ffffff" )->argb(), lightTheme.color( "--background" )->argb() );
    EXPECT_EQ( render::Color::parse( "#292929" )->argb(), darkTheme.color( "--background" )->argb() );
}
