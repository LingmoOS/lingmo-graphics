// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <map>
#include <optional>
#include <string>
#include <string_view>

#include "lingmo/graphics/computed_style.h"
#include "lingmo/graphics/style_node.h"
#include "lingmo/graphics/style_sheet.h"

namespace Lingmo::render
{

// Resolves rules for nodes below one root. Theme variables come from rules
// matching the root node (:root and :root.dark).
class StyleResolver
{
public:
    StyleResolver( const StyleSheet& sheet, const StyleNode& root );

    ComputedStyle compute( const StyleNode& node ) const;

    std::optional< std::string > variable( std::string_view name ) const;
    const std::map< std::string, std::string >& variables() const { return m_variables; }

private:
    const StyleSheet* m_sheet = nullptr;
    std::map< std::string, std::string > m_variables;
};

}  // namespace Lingmo::render
