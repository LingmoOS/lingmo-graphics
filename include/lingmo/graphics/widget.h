// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "lingmo/graphics/computed_style.h"
#include "lingmo/graphics/rect.h"

namespace Lingmo::render
{

class Canvas;
class StyleContext;

// The reference widget tree. It deliberately stays small: layout is explicit
// bounds, styles come from the engine, and painting goes to a Canvas.
class Widget
{
public:
    virtual ~Widget() = default;

    void setStyleType( std::string type );
    const std::string& styleType() const { return m_styleType; }

    void setStyleId( std::string id );
    const std::string& styleId() const { return m_styleId; }

    void addStyleClass( std::string name );
    void setStyleClasses( std::vector< std::string > classes );
    const std::vector< std::string >& styleClasses() const { return m_styleClasses; }

    void setState( std::string_view state, bool enabled );
    bool hasState( std::string_view state ) const;

    void setBounds( const Rect& bounds );
    const Rect& bounds() const { return m_bounds; }

    void addChild( std::unique_ptr< Widget > child );
    const std::vector< std::unique_ptr< Widget > >& children() const { return m_children; }

    void setContext( const StyleContext* context );
    const StyleContext* context() const { return m_context; }

    const ComputedStyle& style() const;

    virtual void paint( Canvas& canvas ) const;

protected:
    virtual void paintSelf( Canvas& canvas ) const { (void)canvas; }

    Color themeColor( std::string_view name, Color fallback ) const;
    double themeLength( std::string_view name, double fallback ) const;
    double fontSize() const;
    void paintFocusRing( Canvas& canvas, const Rect& rect, double radius, double thickness = 2.0 ) const;

private:
    void invalidateStyle();
    void invalidateSubtree();
    void propagateContext();

    std::string m_styleType = "Widget";
    std::string m_styleId;
    std::vector< std::string > m_styleClasses;
    std::vector< std::string > m_states;
    Rect m_bounds;
    std::vector< std::unique_ptr< Widget > > m_children;
    Widget* m_parent = nullptr;
    const StyleContext* m_context = nullptr;

    mutable ComputedStyle m_style;
    mutable bool m_styleValid = false;
    mutable std::uint64_t m_styleGeneration = 0;
};

}  // namespace Lingmo::render
