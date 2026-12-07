// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "lingmo/graphics/style_context.h"

namespace Lingmo::render
{

StyleContext::StyleContext( const StyleSheet& sheet, bool dark )
{
    setSheet( sheet, dark );
}

void
StyleContext::setSheet( const StyleSheet& sheet, bool dark )
{
    m_sheet = sheet;
    m_theme = Theme::fromStyleSheet( m_sheet, dark );
    m_resolver = std::make_unique< StyleResolver >( m_sheet, StyleNode::root( dark ) );
    ++m_generation;
}

}  // namespace Lingmo::render
