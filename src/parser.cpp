// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "lingmo/graphics/style_sheet.h"

#include <algorithm>
#include <cctype>

namespace Lingmo::render
{

namespace
{

constexpr std::size_t kNpos = std::string_view::npos;

bool
isSpace( char c )
{
    return std::isspace( static_cast< unsigned char >( c ) ) != 0;
}

std::string_view
trimmed( std::string_view text )
{
    while ( !text.empty() && isSpace( text.front() ) )
    {
        text.remove_prefix( 1 );
    }
    while ( !text.empty() && isSpace( text.back() ) )
    {
        text.remove_suffix( 1 );
    }
    return text;
}

void
addError( std::vector< ParseError >& errors,
          std::string_view text,
          std::size_t offset,
          ParseErrorCode::Value code,
          std::string message )
{
    ParseError error;
    error.code = code;
    error.message = std::move( message );
    const std::size_t limit = std::min( offset, text.size() );
    for ( std::size_t i = 0; i < limit; ++i )
    {
        if ( text[ i ] == '\n' )
        {
            ++error.line;
            error.column = 1;
        }
        else
        {
            ++error.column;
        }
    }
    errors.push_back( std::move( error ) );
}

// Returns the offset just past a comment, or kNpos when it never closes.
std::size_t
skipComment( std::string_view text, std::size_t offset )
{
    const std::size_t end = text.find( "*/", offset + 2 );
    return end == kNpos ? kNpos : end + 2;
}

// Returns the offset just past a quoted string, or kNpos when it never closes.
std::size_t
skipString( std::string_view text, std::size_t offset )
{
    const char quote = text[ offset ];
    for ( std::size_t i = offset + 1; i < text.size(); ++i )
    {
        if ( text[ i ] == '\\' )
        {
            ++i;
            continue;
        }
        if ( text[ i ] == quote )
        {
            return i + 1;
        }
    }
    return kNpos;
}

std::size_t
skipSpaceAndComments( std::string_view text, std::size_t offset, std::vector< ParseError >& errors )
{
    while ( offset < text.size() )
    {
        if ( isSpace( text[ offset ] ) )
        {
            ++offset;
            continue;
        }
        if ( text[ offset ] == '/' && offset + 1 < text.size() && text[ offset + 1 ] == '*' )
        {
            const std::size_t next = skipComment( text, offset );
            if ( next == kNpos )
            {
                addError( errors, text, offset, ParseErrorCode::UnterminatedComment, "Unterminated comment" );
                return text.size();
            }
            offset = next;
            continue;
        }
        break;
    }
    return offset;
}

// Finds the first occurrence of `target` outside comments, strings and
// parentheses.
std::size_t
findTopLevel( std::string_view text, std::size_t offset, char target )
{
    int parentheses = 0;
    for ( std::size_t i = offset; i < text.size(); )
    {
        if ( text[ i ] == '/' && i + 1 < text.size() && text[ i + 1 ] == '*' )
        {
            const std::size_t next = skipComment( text, i );
            if ( next == kNpos )
            {
                return kNpos;
            }
            i = next;
            continue;
        }
        if ( text[ i ] == '"' || text[ i ] == '\'' )
        {
            const std::size_t next = skipString( text, i );
            if ( next == kNpos )
            {
                return kNpos;
            }
            i = next;
            continue;
        }
        if ( text[ i ] == '(' )
        {
            ++parentheses;
        }
        else if ( text[ i ] == ')' )
        {
            --parentheses;
        }
        else if ( text[ i ] == target && parentheses <= 0 )
        {
            return i;
        }
        ++i;
    }
    return kNpos;
}

std::size_t
findClosingBrace( std::string_view text, std::size_t open )
{
    int depth = 1;
    for ( std::size_t i = open + 1; i < text.size(); )
    {
        if ( text[ i ] == '/' && i + 1 < text.size() && text[ i + 1 ] == '*' )
        {
            const std::size_t next = skipComment( text, i );
            if ( next == kNpos )
            {
                return kNpos;
            }
            i = next;
            continue;
        }
        if ( text[ i ] == '"' || text[ i ] == '\'' )
        {
            const std::size_t next = skipString( text, i );
            if ( next == kNpos )
            {
                return kNpos;
            }
            i = next;
            continue;
        }
        if ( text[ i ] == '{' )
        {
            ++depth;
            if ( depth > 256 )
            {
                return kNpos;
            }
        }
        else if ( text[ i ] == '}' )
        {
            --depth;
            if ( depth == 0 )
            {
                return i;
            }
        }
        ++i;
    }
    return kNpos;
}

struct Part
{
    std::string_view text;
    std::size_t offset = 0;
};

std::vector< Part >
splitTopLevel( std::string_view text, std::size_t base, char separator )
{
    std::vector< Part > parts;
    std::size_t begin = 0;
    int parentheses = 0;
    for ( std::size_t i = 0; i < text.size(); )
    {
        if ( text[ i ] == '/' && i + 1 < text.size() && text[ i + 1 ] == '*' )
        {
            const std::size_t next = skipComment( text, i );
            if ( next == kNpos )
            {
                break;
            }
            i = next;
            continue;
        }
        if ( text[ i ] == '"' || text[ i ] == '\'' )
        {
            const std::size_t next = skipString( text, i );
            if ( next == kNpos )
            {
                break;
            }
            i = next;
            continue;
        }
        if ( text[ i ] == '(' )
        {
            ++parentheses;
        }
        else if ( text[ i ] == ')' )
        {
            --parentheses;
        }
        else if ( text[ i ] == separator && parentheses <= 0 )
        {
            parts.push_back( { text.substr( begin, i - begin ), base + begin } );
            begin = i + 1;
        }
        ++i;
    }
    parts.push_back( { text.substr( begin ), base + begin } );
    return parts;
}

std::string
lower( std::string_view text )
{
    std::string result( text );
    std::transform( result.begin(),
                    result.end(),
                    result.begin(),
                    []( unsigned char c ) { return static_cast< char >( std::tolower( c ) ); } );
    return result;
}

bool
validPropertyName( std::string_view name )
{
    if ( name.empty() )
    {
        return false;
    }
    if ( name.rfind( "--", 0 ) == 0 )
    {
        return name.size() > 2;
    }
    for ( char c : name )
    {
        if ( !std::isalnum( static_cast< unsigned char >( c ) ) && c != '-' )
        {
            return false;
        }
    }
    return std::isalpha( static_cast< unsigned char >( name.front() ) ) || name.front() == '-';
}

std::string_view
stripImportant( std::string_view value )
{
    value = trimmed( value );
    constexpr std::string_view important = "!important";
    if ( value.size() >= important.size() && lower( value.substr( value.size() - important.size() ) ) == important )
    {
        value.remove_suffix( important.size() );
    }
    return trimmed( value );
}

// Replaces complete comments with spaces, keeping newlines so error offsets and
// line numbers still match the original file. Unterminated comments are left
// for the parser to report.
std::string
blankComments( std::string_view text )
{
    std::string result( text );
    for ( std::size_t i = 0; i < result.size(); )
    {
        if ( result[ i ] == '"' || result[ i ] == '\'' )
        {
            const std::size_t next = skipString( result, i );
            if ( next == kNpos )
            {
                break;
            }
            i = next;
            continue;
        }
        if ( result[ i ] == '/' && i + 1 < result.size() && result[ i + 1 ] == '*' )
        {
            const std::size_t end = result.find( "*/", i + 2 );
            if ( end == kNpos )
            {
                break;
            }
            for ( std::size_t j = i; j < end + 2; ++j )
            {
                if ( result[ j ] != '\n' )
                {
                    result[ j ] = ' ';
                }
            }
            i = end + 2;
            continue;
        }
        ++i;
    }
    return result;
}

}  // namespace

ParseResult
parseStyleSheet( std::string_view text, const ParseOptions& options )
{
    std::vector< Rule > rules;
    std::vector< ParseError > errors;
    std::size_t offset = 0;
    std::size_t declarationCount = 0;

    if ( text.size() > options.maxInputSize )
    {
        addError( errors, text, 0, ParseErrorCode::InputTooLarge, "Style sheet is larger than the configured limit" );
        return { StyleSheet( std::vector< Rule > { } ), std::move( errors ) };
    }

    const std::string sanitized = blankComments( text );
    text = sanitized;

    while ( true )
    {
        offset = skipSpaceAndComments( text, offset, errors );
        if ( offset >= text.size() )
        {
            break;
        }
        if ( rules.size() >= options.maxRules )
        {
            addError( errors,
                      text,
                      offset,
                      ParseErrorCode::TooManyRules,
                      "Style sheet has more rules than the configured limit" );
            break;
        }
        if ( text[ offset ] == '}' )
        {
            addError( errors, text, offset, ParseErrorCode::UnexpectedBrace, "Unexpected '}'" );
            ++offset;
            continue;
        }

        if ( text[ offset ] == '@' )
        {
            const std::size_t semicolon = findTopLevel( text, offset, ';' );
            const std::size_t open = findTopLevel( text, offset, '{' );
            if ( semicolon != kNpos && ( open == kNpos || semicolon < open ) )
            {
                addError( errors, text, offset, ParseErrorCode::UnsupportedAtRule, "At-rules are not supported" );
                offset = semicolon + 1;
                continue;
            }
            if ( open == kNpos )
            {
                addError( errors, text, offset, ParseErrorCode::UnsupportedAtRule, "At-rules are not supported" );
                break;
            }
            const std::size_t close = findClosingBrace( text, open );
            addError( errors, text, offset, ParseErrorCode::UnsupportedAtRule, "At-rules are not supported" );
            if ( close == kNpos )
            {
                break;
            }
            offset = close + 1;
            continue;
        }

        const std::size_t selectorOffset = offset;
        const std::size_t open = findTopLevel( text, offset, '{' );
        if ( open == kNpos )
        {
            addError( errors, text, offset, ParseErrorCode::ExpectedBlock, "Expected '{'" );
            break;
        }
        const std::size_t close = findClosingBrace( text, open );
        if ( close == kNpos )
        {
            addError( errors, text, open, ParseErrorCode::UnterminatedRule, "Unterminated rule" );
        }

        const std::string_view selectorText = text.substr( offset, open - offset );
        const std::string_view body
            = close == kNpos ? text.substr( open + 1 ) : text.substr( open + 1, close - open - 1 );
        const std::size_t bodyOffset = open + 1;
        offset = close == kNpos ? text.size() : close + 1;

        std::vector< Selector > selectors;
        for ( const Part& part : splitTopLevel( selectorText, selectorOffset, ',' ) )
        {
            const std::string_view candidate = trimmed( part.text );
            if ( candidate.empty() )
            {
                addError( errors, text, part.offset, ParseErrorCode::EmptySelector, "Empty selector" );
                continue;
            }
            const auto selector = Selector::parse( candidate );
            if ( !selector )
            {
                addError( errors, text, part.offset, ParseErrorCode::UnsupportedSelector, "Unsupported selector" );
                continue;
            }
            selectors.push_back( *selector );
        }
        if ( selectors.empty() )
        {
            if ( close == kNpos )
            {
                break;
            }
            continue;
        }

        std::vector< Declaration > declarations;
        for ( const Part& part : splitTopLevel( body, bodyOffset, ';' ) )
        {
            const std::string_view declaration = trimmed( part.text );
            if ( declaration.empty() )
            {
                continue;
            }
            if ( declarationCount >= options.maxDeclarations )
            {
                addError( errors,
                          text,
                          part.offset,
                          ParseErrorCode::TooManyDeclarations,
                          "Style sheet has more declarations than the configured limit" );
                break;
            }
            ++declarationCount;
            const std::size_t colon = findTopLevel( declaration, 0, ':' );
            if ( colon == kNpos )
            {
                addError(
                    errors, text, part.offset, ParseErrorCode::InvalidDeclaration, "Expected ':' in declaration" );
                continue;
            }
            const std::string rawProperty( trimmed( declaration.substr( 0, colon ) ) );
            const std::string property = rawProperty.rfind( "--", 0 ) == 0 ? rawProperty : lower( rawProperty );
            const std::string_view value = stripImportant( declaration.substr( colon + 1 ) );
            if ( !validPropertyName( property ) )
            {
                addError( errors, text, part.offset, ParseErrorCode::InvalidProperty, "Invalid property name" );
                continue;
            }
            if ( value.empty() )
            {
                addError( errors, text, part.offset, ParseErrorCode::EmptyValue, "Empty value" );
                continue;
            }
            declarations.push_back( { property, std::string( value ) } );
        }

        if ( declarations.empty() )
        {
            if ( close == kNpos )
            {
                break;
            }
            continue;
        }

        Rule rule;
        rule.selectors = std::move( selectors );
        rule.declarations = std::move( declarations );
        rule.order = rules.size();
        rules.push_back( std::move( rule ) );

        if ( close == kNpos )
        {
            break;
        }
    }

    return { StyleSheet( std::move( rules ) ), std::move( errors ) };
}

ParseResult
StyleSheet::parse( std::string_view text, const ParseOptions& options )
{
    return parseStyleSheet( text, options );
}

}  // namespace Lingmo::render
