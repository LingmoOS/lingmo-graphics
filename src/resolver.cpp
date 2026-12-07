// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "lingmo/graphics/resolver.h"

#include <algorithm>
#include <cctype>
#include <set>
#include <utility>

#include "lingmo/graphics/value.h"

namespace Lingmo::render
{

namespace
{

bool
isSpace( char c )
{
    return std::isspace( static_cast< unsigned char >( c ) ) != 0;
}

std::string_view
trimmed( std::string_view text )
{
    while ( !text.empty() && isSpace( text.front() ) )
    {
        text.remove_prefix( 1 );
    }
    while ( !text.empty() && isSpace( text.back() ) )
    {
        text.remove_suffix( 1 );
    }
    return text;
}

bool
isCustomProperty( std::string_view property )
{
    return property.rfind( "--", 0 ) == 0;
}

std::vector< std::pair< int, const Rule* > >
orderedRules( const StyleSheet& sheet, const StyleNode& node )
{
    std::vector< std::pair< int, const Rule* > > matched;
    for ( const Rule& rule : sheet.rules() )
    {
        int specificity = -1;
        for ( const Selector& selector : rule.selectors )
        {
            if ( selector.matches( node ) )
            {
                specificity = std::max( specificity, selector.specificity() );
            }
        }
        if ( specificity >= 0 )
        {
            matched.emplace_back( specificity, &rule );
        }
    }
    std::stable_sort( matched.begin(),
                      matched.end(),
                      []( const auto& a, const auto& b )
                      {
                          if ( a.first != b.first )
                          {
                              return a.first < b.first;
                          }
                          return a.second->order < b.second->order;
                      } );
    return matched;
}

std::optional< std::string >
resolveValue( std::string_view value,
              const std::map< std::string, std::string >& variables,
              std::set< std::string >& active,
              int depth )
{
    const std::string_view text = trimmed( value );
    if ( depth > 16 || text.rfind( "var(", 0 ) != 0 || text.back() != ')' )
    {
        return std::string( text );
    }

    std::string_view inner = trimmed( text.substr( 4, text.size() - 5 ) );

    int parentheses = 0;
    std::size_t comma = std::string_view::npos;
    for ( std::size_t i = 0; i < inner.size(); ++i )
    {
        if ( inner[ i ] == '(' )
        {
            ++parentheses;
        }
        else if ( inner[ i ] == ')' )
        {
            --parentheses;
        }
        else if ( inner[ i ] == ',' && parentheses == 0 )
        {
            comma = i;
            break;
        }
    }

    const std::string name( trimmed( inner.substr( 0, comma ) ) );
    const auto found = variables.find( name );
    if ( found != variables.end() && !active.contains( name ) )
    {
        active.insert( name );
        auto result = resolveValue( found->second, variables, active, depth + 1 );
        active.erase( name );
        return result;
    }
    if ( comma != std::string_view::npos )
    {
        return resolveValue( inner.substr( comma + 1 ), variables, active, depth + 1 );
    }
    return std::nullopt;
}

}  // namespace

StyleResolver::StyleResolver( const StyleSheet& sheet, const StyleNode& root )
    : m_sheet( &sheet )
{
    std::map< std::string, std::string > declared;
    for ( const auto& [ specificity, rule ] : orderedRules( sheet, root ) )
    {
        (void)specificity;
        for ( const Declaration& declaration : rule->declarations )
        {
            if ( isCustomProperty( declaration.property ) )
            {
                declared[ declaration.property ] = declaration.value;
            }
        }
    }
    for ( const auto& [ name, value ] : declared )
    {
        std::set< std::string > active { name };
        m_variables[ name ] = resolveValue( value, declared, active, 0 ).value_or( value );
    }
}

std::optional< std::string >
StyleResolver::variable( std::string_view name ) const
{
    const auto found = m_variables.find( std::string( name ) );
    if ( found == m_variables.end() )
    {
        return std::nullopt;
    }
    return found->second;
}

ComputedStyle
StyleResolver::compute( const StyleNode& node ) const
{
    // Custom properties inherit. Walk from the root-most ancestor down,
    // collecting declarations first and resolving them afterwards so that
    // forward references inside one node work.
    std::vector< const StyleNode* > chain;
    for ( const StyleNode* current = &node; current; current = current->parent )
    {
        chain.push_back( current );
    }
    std::reverse( chain.begin(), chain.end() );

    std::map< std::string, std::string > declared = m_variables;
    for ( const StyleNode* current : chain )
    {
        for ( const auto& [ specificity, rule ] : orderedRules( *m_sheet, *current ) )
        {
            (void)specificity;
            for ( const Declaration& declaration : rule->declarations )
            {
                if ( isCustomProperty( declaration.property ) )
                {
                    declared[ declaration.property ] = declaration.value;
                }
            }
        }
    }

    std::map< std::string, std::string > variables;
    for ( const auto& [ name, value ] : declared )
    {
        std::set< std::string > active { name };
        variables[ name ] = resolveValue( value, declared, active, 0 ).value_or( value );
    }

    ComputedStyle style;
    style.custom_properties = variables;

    for ( const auto& [ specificity, rule ] : orderedRules( *m_sheet, node ) )
    {
        (void)specificity;
        for ( const Declaration& declaration : rule->declarations )
        {
            if ( isCustomProperty( declaration.property ) )
            {
                continue;
            }

            std::set< std::string > active;
            const auto value = resolveValue( declaration.value, variables, active, 0 );
            if ( !value )
            {
                continue;
            }

            const std::string& property = declaration.property;
            if ( property == "color" )
            {
                if ( auto color = Color::parse( *value ) )
                {
                    style.color = *color;
                }
            }
            else if ( property == "background-color" )
            {
                if ( auto color = Color::parse( *value ) )
                {
                    style.background_color = *color;
                }
            }
            else if ( property == "border-color" )
            {
                if ( auto color = Color::parse( *value ) )
                {
                    style.border_color = *color;
                }
            }
            else if ( property == "border-radius" )
            {
                if ( auto length = Length::parse( *value ) )
                {
                    style.border_radius = *length;
                }
            }
            else if ( property == "border-width" )
            {
                if ( auto length = Length::parse( *value ) )
                {
                    style.border_width = std::max( 0.0, length->resolve() );
                }
                else if ( auto number = parseNumber( *value ) )
                {
                    style.border_width = std::max( 0.0, *number );
                }
            }
            else if ( property == "font-size" )
            {
                if ( auto length = Length::parse( *value ) )
                {
                    style.font_size = *length;
                }
            }
            else if ( property == "font-family" )
            {
                style.font_family = unquote( *value );
            }
            else if ( property == "font-weight" )
            {
                if ( auto weight = parseFontWeight( *value ) )
                {
                    style.font_weight = *weight;
                }
            }
            else if ( property == "opacity" )
            {
                if ( auto number = parseNumber( *value ) )
                {
                    style.opacity = std::clamp( *number, 0.0, 1.0 );
                }
            }
        }
    }
    return style;
}

}  // namespace Lingmo::render
