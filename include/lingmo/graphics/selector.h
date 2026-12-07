// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "lingmo/graphics/style_node.h"

namespace Lingmo::render
{

// A compound selector: Type.class#id:state. Descendant and child combinators,
// attribute selectors and pseudo-elements are not part of the first version.
class Selector
{
public:
    Selector() = default;

    static std::optional< Selector > parse( std::string_view text );

    bool matches( const StyleNode& node ) const;

    // id > class/state > type, as in CSS.
    int specificity() const;

    const std::string& type() const { return m_type; }
    const std::string& id() const { return m_id; }
    const std::vector< std::string >& classes() const { return m_classes; }
    const std::vector< std::string >& states() const { return m_states; }

private:
    std::string m_type;
    std::string m_id;
    std::vector< std::string > m_classes;
    std::vector< std::string > m_states;
};

}  // namespace Lingmo::render
