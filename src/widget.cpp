// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "lingmo/graphics/widget.h"

#include <algorithm>
#include <utility>

#include "lingmo/graphics/canvas.h"
#include "lingmo/graphics/style_context.h"

namespace Lingmo::render {

void Widget::setStyleType(std::string type)
{
    m_styleType = std::move(type);
    invalidateStyle();
}

void Widget::setStyleId(std::string id)
{
    m_styleId = std::move(id);
    invalidateStyle();
}

void Widget::addStyleClass(std::string name)
{
    m_styleClasses.push_back(std::move(name));
    invalidateStyle();
}

void Widget::setStyleClasses(std::vector<std::string> classes)
{
    m_styleClasses = std::move(classes);
    invalidateStyle();
}

void Widget::setState(std::string_view state, bool enabled)
{
    const std::string name(state);
    const auto found = std::find(m_states.begin(), m_states.end(), name);
    if (enabled && found == m_states.end()) {
        m_states.push_back(name);
        invalidateStyle();
    } else if (!enabled && found != m_states.end()) {
        m_states.erase(found);
        invalidateStyle();
    }
}

bool Widget::hasState(std::string_view state) const
{
    return std::find(m_states.begin(), m_states.end(), state) != m_states.end();
}

void Widget::setBounds(const Rect &bounds)
{
    m_bounds = bounds;
}

void Widget::addChild(std::unique_ptr<Widget> child)
{
    if (!child)
        return;
    child->setContext(m_context);
    m_children.push_back(std::move(child));
}

void Widget::setContext(const StyleContext *context)
{
    m_context = context;
    invalidateStyle();
    for (const std::unique_ptr<Widget> &child : m_children)
        child->setContext(context);
}

const ComputedStyle &Widget::style() const
{
    if (!m_context) {
        m_style = {};
        m_styleValid = true;
        m_styleGeneration = 0;
        return m_style;
    }

    if (m_styleValid && m_styleGeneration == m_context->generation())
        return m_style;

    StyleNode node;
    node.type = m_styleType;
    node.id = m_styleId;
    node.classes = m_styleClasses;
    for (const std::string &state : m_states)
        node.states.insert(state);
    // Ancestor combinators are not part of the first version, so the node does
    // not need its parent chain here.
    m_style = m_context->resolver().compute(node);
    m_styleGeneration = m_context->generation();
    m_styleValid = true;
    return m_style;
}

void Widget::paint(Canvas &canvas) const
{
    paintSelf(canvas);
    for (const std::unique_ptr<Widget> &child : m_children)
        child->paint(canvas);
}

Color Widget::themeColor(std::string_view name, Color fallback) const
{
    if (!m_context)
        return fallback;
    return m_context->theme().color(name).value_or(fallback);
}

double Widget::themeLength(std::string_view name, double fallback) const
{
    if (!m_context)
        return fallback;
    const auto length = m_context->theme().length(name);
    if (!length)
        return fallback;
    return length->resolve(m_bounds.height, 14);
}

double Widget::fontSize() const
{
    if (const auto &size = style().font_size)
        return size->resolve(m_bounds.height, 14);
    return themeLength("--font-size", 14);
}

void Widget::invalidateStyle()
{
    m_styleValid = false;
}

} // namespace Lingmo::render
