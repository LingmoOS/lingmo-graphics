// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "lingmo/graphics/widget.h"

#include <algorithm>
#include <utility>

#include "lingmo/graphics/canvas.h"
#include "lingmo/graphics/style_context.h"

namespace Lingmo::render
{

void
Widget::setStyleType( std::string type )
{
    m_styleType = std::move( type );
    invalidateSubtree();
}

void
Widget::setStyleId( std::string id )
{
    m_styleId = std::move( id );
    invalidateSubtree();
}

void
Widget::addStyleClass( std::string name )
{
    m_styleClasses.push_back( std::move( name ) );
    invalidateSubtree();
}

void
Widget::setStyleClasses( std::vector< std::string > classes )
{
    m_styleClasses = std::move( classes );
    invalidateSubtree();
}

void
Widget::setState( std::string_view state, bool enabled )
{
    const std::string name( state );
    const auto found = std::find( m_states.begin(), m_states.end(), name );
    if ( enabled && found == m_states.end() )
    {
        m_states.push_back( name );
        invalidateSubtree();
    }
    else if ( !enabled && found != m_states.end() )
    {
        m_states.erase( found );
        invalidateSubtree();
    }
}

bool
Widget::hasState( std::string_view state ) const
{
    return std::find( m_states.begin(), m_states.end(), state ) != m_states.end();
}

void
Widget::setBounds( const Rect& bounds )
{
    m_bounds = bounds;
}

void
Widget::addChild( std::unique_ptr< Widget > child )
{
    if ( !child )
    {
        return;
    }
    child->m_parent = this;
    child->setContext( m_context );
    m_children.push_back( std::move( child ) );
}

void
Widget::setContext( const StyleContext* context )
{
    m_context = context;
    invalidateStyle();
    for ( const std::unique_ptr< Widget >& child : m_children )
    {
        child->setContext( context );
    }
}

const ComputedStyle&
Widget::style() const
{
    if ( !m_context )
    {
        m_style = { };
        m_styleValid = true;
        m_styleGeneration = 0;
        return m_style;
    }

    if ( m_styleValid && m_styleGeneration == m_context->generation() )
    {
        return m_style;
    }

    // Custom properties inherit, so keep the ancestor chain alive while the
    // resolver reads it.
    std::vector< StyleNode > chain;
    for ( const Widget* current = this; current; current = current->m_parent )
    {
        StyleNode ancestor;
        ancestor.type = current->m_styleType;
        ancestor.id = current->m_styleId;
        ancestor.classes = current->m_styleClasses;
        for ( const std::string& state : current->m_states )
        {
            ancestor.states.insert( state );
        }
        chain.push_back( std::move( ancestor ) );
    }
    std::reverse( chain.begin(), chain.end() );
    for ( std::size_t i = 1; i < chain.size(); ++i )
    {
        chain[ i ].parent = &chain[ i - 1 ];
    }

    m_style = m_context->resolver().compute( chain.back() );
    m_styleGeneration = m_context->generation();
    m_styleValid = true;
    return m_style;
}

void
Widget::paint( Canvas& canvas ) const
{
    paintSelf( canvas );
    for ( const std::unique_ptr< Widget >& child : m_children )
    {
        child->paint( canvas );
    }
}

Color
Widget::themeColor( std::string_view name, Color fallback ) const
{
    if ( !m_context )
    {
        return fallback;
    }
    return m_context->theme().color( name ).value_or( fallback );
}

double
Widget::themeLength( std::string_view name, double fallback ) const
{
    if ( !m_context )
    {
        return fallback;
    }
    const auto length = m_context->theme().length( name );
    if ( !length )
    {
        return fallback;
    }
    return length->resolve( m_bounds.height, 14 );
}

double
Widget::fontSize() const
{
    if ( const auto& size = style().font_size )
    {
        return size->resolve( m_bounds.height, 14 );
    }
    return themeLength( "--font-size", 14 );
}

void
Widget::paintFocusRing( Canvas& canvas, const Rect& rect, double radius, double thickness ) const
{
    if ( !hasState( "focus" ) || thickness <= 0 )
    {
        return;
    }

    const Color outer = themeColor( "--colorStrokeFocus1", themeColor( "--focus-ring-color", { 0xFF, 0xFF, 0xFF } ) );
    const Color inner = themeColor( "--colorStrokeFocus2", themeColor( "--focus-ring-color", { 0x00, 0x00, 0x00 } ) );

    const Rect outerRect {
        rect.x - thickness * 2, rect.y - thickness * 2, rect.width + thickness * 4, rect.height + thickness * 4
    };
    canvas.strokeRoundedRect( outerRect, radius + thickness * 2, thickness, outer );

    const Rect innerRect {
        rect.x - thickness, rect.y - thickness, rect.width + thickness * 2, rect.height + thickness * 2
    };
    canvas.strokeRoundedRect( innerRect, radius + thickness, thickness, inner );
}

void
Widget::invalidateStyle()
{
    m_styleValid = false;
}

void
Widget::invalidateSubtree()
{
    invalidateStyle();
    for ( const std::unique_ptr< Widget >& child : m_children )
    {
        child->invalidateSubtree();
    }
}

}  // namespace Lingmo::render
