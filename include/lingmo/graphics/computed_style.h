// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <map>
#include <optional>
#include <string>

#include "lingmo/graphics/color.h"
#include "lingmo/graphics/length.h"

namespace Lingmo::render
{

// The properties the engine understands. Anything else in a style sheet is
// kept for forward compatibility but ignored by the resolver.
struct ComputedStyle
{
    std::optional< Color > color;
    std::optional< Color > background_color;
    std::optional< Color > border_color;
    std::optional< Length > border_radius;
    std::optional< double > border_width;
    std::optional< Length > font_size;
    std::optional< std::string > font_family;
    std::optional< int > font_weight;
    std::optional< double > opacity;

    // Custom properties declared on this node.
    std::map< std::string, std::string > custom_properties;
};

}  // namespace Lingmo::render
