// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <memory>
#include <string_view>
#include <vector>

#include "lingmo/graphics/color.h"
#include "lingmo/graphics/image.h"
#include "lingmo/graphics/rect.h"

namespace Lingmo::render
{

class TextEngine;

// A small software canvas for the reference widgets. Drawing happens at a
// supersampled resolution and is downsampled by image(), which keeps edges
// smooth without a GPU.
class Canvas
{
public:
    explicit Canvas( int width, int height, int supersample = 3 );
    Canvas( int width, int height, int supersample, double renderScale );
    ~Canvas();

    Canvas( const Canvas& ) = delete;
    Canvas& operator=( const Canvas& ) = delete;

    int width() const { return m_width; }
    int height() const { return m_height; }
    int supersample() const { return m_supersample; }
    int renderScale() const { return m_renderScale; }

    void clear( Color color );
    void fillRect( const Rect& rect, Color color );
    void fillRoundedRect( const Rect& rect, double radius, Color color );
    // A soft drop shadow behind `rect`: the shape is offset, expanded by
    // `spread` and faded over `blur` pixels.
    void fillShadow( const Rect& rect,
                     double radius,
                     double offset_x,
                     double offset_y,
                     double blur,
                     double spread,
                     Color color );
    void strokeRoundedRect( const Rect& rect, double radius, double thickness, Color color );
    void drawLine( double x1, double y1, double x2, double y2, double thickness, Color color );
    void drawText( double x, double baseline, std::string_view text, double pixelSize, Color color, int weight = 400 );

    double measureText( std::string_view text, double pixelSize, int weight = 400 ) const;
    double ascent( double pixelSize, int weight = 400 ) const;
    double descent( double pixelSize, int weight = 400 ) const;

    Image image() const;

private:
    void blend( int x, int y, Color color );
    int m_width = 0;
    int m_height = 0;
    int m_supersample = 1;
    int m_renderScale = 1;
    int m_scale = 1;
    std::vector< std::uint32_t > m_pixels;
    std::unique_ptr< TextEngine > m_text;
};

}  // namespace Lingmo::render
