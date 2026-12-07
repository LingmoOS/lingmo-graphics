// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "lingmo/graphics/selector.h"

namespace Lingmo::render {

struct Declaration
{
    std::string property;
    std::string value;
};

struct Rule
{
    std::vector<Selector> selectors;
    std::vector<Declaration> declarations;
    std::size_t order = 0;
};

struct ParseError
{
    std::size_t line = 1;
    std::size_t column = 1;
    std::string message;
};

struct ParseResult;

// A parsed style sheet. Parsing never throws on malformed input: it reports
// errors and keeps the rules it could understand.
class StyleSheet
{
public:
    StyleSheet() = default;

    static ParseResult parse(std::string_view text);

    const std::vector<Rule> &rules() const { return m_rules; }
    bool empty() const { return m_rules.empty(); }

private:
    explicit StyleSheet(std::vector<Rule> rules)
        : m_rules(std::move(rules))
    {
    }

    std::vector<Rule> m_rules;

    friend ParseResult parseStyleSheet(std::string_view text);
};

struct ParseResult
{
    StyleSheet sheet;
    std::vector<ParseError> errors;

    bool ok() const { return errors.empty(); }
};

} // namespace Lingmo::render
