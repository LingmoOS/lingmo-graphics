// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <array>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "lingmo/graphics/color.h"
#include "lingmo/graphics/length.h"

namespace Lingmo::render
{

// One entry of the `transition` property. Durations and delays are in seconds;
// timing holds the cubic-bezier control points of the CSS timing function.
struct TransitionSpec
{
    std::string property = "all";
    double duration = 0;
    double delay = 0;
    std::array< double, 4 > timing { 0.25, 0.1, 0.25, 1.0 };
    // When positive, the timing function is steps(count, step_start).
    int timing_steps = 0;
    bool timing_step_start = false;
};

// One entry of the `animation` property. Iterations may be infinite.
struct AnimationSpec
{
    std::string name;
    double duration = 0;
    double delay = 0;
    double iterations = 1;
    std::array< double, 4 > timing { 0.25, 0.1, 0.25, 1.0 };
    int timing_steps = 0;
    bool timing_step_start = false;
    bool alternate = false;
    bool reverse = false;
    bool fill_backwards = false;
    bool fill_forwards = false;
};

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

    // Transitions and animations that apply to this node, in declaration order.
    std::vector< TransitionSpec > transitions;
    std::vector< AnimationSpec > animations;

    // Custom properties declared on this node.
    std::map< std::string, std::string > custom_properties;
};

}  // namespace Lingmo::render
