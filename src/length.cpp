// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "lingmo/graphics/length.h"

#include <cctype>
#include <string>

#include "lingmo/graphics/value.h"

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

}  // namespace

std::optional< Length >
Length::parse( std::string_view text )
{
    text = trimmed( text );
    if ( text.empty() )
    {
        return std::nullopt;
    }

    Length length;
    if ( text.ends_with( "px" ) )
    {
        length.unit = Unit::Pixels;
        text.remove_suffix( 2 );
    }
    else if ( text.ends_with( "%" ) )
    {
        length.unit = Unit::Percent;
        text.remove_suffix( 1 );
    }
    else if ( text.ends_with( "em" ) )
    {
        length.unit = Unit::Em;
        text.remove_suffix( 2 );
    }

    const auto number = parseNumber( trimmed( text ) );
    if ( !number )
    {
        return std::nullopt;
    }
    length.value = *number;
    return length;
}

double
Length::resolve( double basis, double fontSize ) const
{
    switch ( unit )
    {
    case Unit::Percent:
        return basis * value / 100.0;
    case Unit::Em:
        return fontSize * value;
    case Unit::None:
    case Unit::Pixels:
        break;
    }
    return value;
}

}  // namespace Lingmo::render
