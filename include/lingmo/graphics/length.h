// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <optional>
#include <string_view>

namespace Lingmo::render
{

// A CSS length. Percentages resolve against a supplied basis, em against a
// supplied font size.
struct Length
{
    enum class Unit
    {
        None,
        Pixels,
        Percent,
        Em,
    };

    double value = 0;
    Unit unit = Unit::None;

    static std::optional< Length > parse( std::string_view text );

    double resolve( double basis = 0, double fontSize = 0 ) const;

    bool operator==( const Length& ) const = default;
};

}  // namespace Lingmo::render
