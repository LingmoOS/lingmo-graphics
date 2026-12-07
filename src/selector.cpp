// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "lingmo/graphics/selector.h"

#include <cctype>

namespace Lingmo::render
{

namespace
{

std::string_view
trimmed( std::string_view text )
{
    while ( !text.empty() && std::isspace( static_cast< unsigned char >( text.front() ) ) )
    {
        text.remove_prefix( 1 );
    }
    while ( !text.empty() && std::isspace( static_cast< unsigned char >( text.back() ) ) )
    {
        text.remove_suffix( 1 );
    }
    return text;
}

bool
identifierCharacter( char c )
{
    return std::isalnum( static_cast< unsigned char >( c ) ) || c == '_' || c == '-';
}

bool
identifierStart( char c )
{
    return std::isalpha( static_cast< unsigned char >( c ) ) || c == '_' || c == '-';
}

}  // namespace

std::optional< Selector >
Selector::parse( std::string_view text )
{
    text = trimmed( text );
    if ( text.empty() )
    {
        return std::nullopt;
    }

    Selector selector;
    std::size_t i = 0;

    if ( text[ i ] == '*' )
    {
        ++i;
    }
    else if ( identifierStart( text[ i ] ) )
    {
        const std::size_t begin = i;
        while ( i < text.size() && identifierCharacter( text[ i ] ) )
        {
            ++i;
        }
        selector.m_type = std::string( text.substr( begin, i - begin ) );
    }

    while ( i < text.size() )
    {
        const char marker = text[ i ];
        if ( marker != '.' && marker != '#' && marker != ':' )
        {
            return std::nullopt;
        }
        ++i;
        const std::size_t begin = i;
        while ( i < text.size() && identifierCharacter( text[ i ] ) )
        {
            ++i;
        }
        if ( i == begin )
        {
            return std::nullopt;
        }

        const std::string name( text.substr( begin, i - begin ) );
        if ( marker == '.' )
        {
            selector.m_classes.push_back( name );
        }
        else if ( marker == '#' )
        {
            selector.m_id = name;
        }
        else
        {
            selector.m_states.push_back( name );
        }
    }

    if ( selector.m_type.empty() && selector.m_id.empty() && selector.m_classes.empty() && selector.m_states.empty() )
    {
        return std::nullopt;
    }
    return selector;
}

bool
Selector::matches( const StyleNode& node ) const
{
    if ( !m_type.empty() && m_type != node.type )
    {
        return false;
    }
    if ( !m_id.empty() && m_id != node.id )
    {
        return false;
    }
    for ( const std::string& name : m_classes )
    {
        if ( !node.hasClass( name ) )
        {
            return false;
        }
    }
    for ( const std::string& state : m_states )
    {
        if ( !node.hasState( state ) )
        {
            return false;
        }
    }
    return true;
}

int
Selector::specificity() const
{
    return 100 * !m_id.empty() + 10 * int( m_classes.size() + m_states.size() ) + !m_type.empty();
}

}  // namespace Lingmo::render
