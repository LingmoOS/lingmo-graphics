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
    m_dark = dark;
    m_theme = Theme::fromStyleSheet( m_sheet, dark );
    m_resolver = std::make_unique< StyleResolver >( m_sheet, StyleNode::root( dark ), m_reduced_motion );
    ++m_generation;
}

void
StyleContext::setReducedMotion( bool reduced )
{
    if ( m_reduced_motion == reduced )
    {
        return;
    }
    m_reduced_motion = reduced;
    m_resolver = std::make_unique< StyleResolver >( m_sheet, StyleNode::root( m_dark ), m_reduced_motion );
    ++m_generation;
}

}  // namespace Lingmo::render
