// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <string>

#include "lingmo/graphics/widget.h"

namespace Lingmo::render
{

class Button : public Widget
{
public:
    Button();

    void setText( std::string text );
    const std::string& text() const { return m_text; }

protected:
    void paintSelf( Canvas& canvas ) const override;

private:
    std::string m_text;
};

class Label : public Widget
{
public:
    Label();

    void setText( std::string text );
    const std::string& text() const { return m_text; }

protected:
    void paintSelf( Canvas& canvas ) const override;

private:
    std::string m_text;
};

class CheckBox : public Widget
{
public:
    CheckBox();

    void setText( std::string text );
    const std::string& text() const { return m_text; }

protected:
    void paintSelf( Canvas& canvas ) const override;

private:
    std::string m_text;
};

class Switch : public Widget
{
public:
    Switch();

protected:
    void paintSelf( Canvas& canvas ) const override;
};

class TextField : public Widget
{
public:
    TextField();

    void setText( std::string text );
    void setPlaceholder( std::string placeholder );

protected:
    void paintSelf( Canvas& canvas ) const override;

private:
    std::string m_text;
    std::string m_placeholder;
};

}  // namespace Lingmo::render
