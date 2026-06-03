#include "../include/Lexer.h"
#include <cctype>
#include <iostream>

Lexer::Lexer(const std::string& source) : source(source) {
    // Initialize our keyword dictionary based on your scope
    keywords["let"] = TokenType::LET;
    keywords["if"] = TokenType::IF;
    keywords["else"] = TokenType::ELSE;
    keywords["while"] = TokenType::WHILE;
    keywords["print"] = TokenType::PRINT;
    keywords["input"] = TokenType::INPUT;
    keywords["true"] = TokenType::TRUE_LITERAL;
    keywords["false"] = TokenType::FALSE_LITERAL;
}

std::vector<Token> Lexer::scanTokens() {
    while (!isAtEnd()) {
        // We are at the beginning of the next lexeme.
        start = current;
        scanToken();
    }

    // Always append an EOF token at the end to help the Parser later
    tokens.push_back({TokenType::END_OF_FILE, "", line});
    return tokens;
}

void Lexer::scanToken() {
    char c = advance();
    switch (c) {
        // Single characters
        case '(': addToken(TokenType::LEFT_PAREN); break;
        case ')': addToken(TokenType::RIGHT_PAREN); break;
        case '{': addToken(TokenType::LEFT_BRACE); break;
        case '}': addToken(TokenType::RIGHT_BRACE); break;
        case ';': addToken(TokenType::SEMICOLON); break;
        case '+': addToken(TokenType::PLUS); break;
        case '-': addToken(TokenType::MINUS); break;
        case '*': addToken(TokenType::STAR); break;
        case '/': addToken(TokenType::SLASH); break;
        case '<': addToken(TokenType::LESS); break;

        // One or two characters (e.g., = vs ==)
        case '=':
            addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
            break;

        // --- NEW: Read Strings ---
        case '"': 
            stringLiteral(); 
            break;

        // Ignore whitespace
        case ' ':
        case '\r':
        case '\t':
            break;
        case '\n':
            line++;
            break;

        default:
            if (std::isdigit(c)) {
                number();
            } else if (std::isalpha(c) || c == '_') {
                identifier();
            } else {
                std::cerr << "Line " << line << ": Unexpected character '" << c << "'\n";
            }
            break;
    }
}

// --- NEW: Read continuous characters until the closing quote ---
void Lexer::stringLiteral() {
    while (peek() != '"' && !isAtEnd()) {
        if (peek() == '\n') line++;
        advance();
    }

    if (isAtEnd()) {
        std::cerr << "Line " << line << ": Unterminated string.\n";
        return;
    }

    // Consume the closing quote ".
    advance();

    // Add the token (the lexeme will look like "Hello", including the quotes)
    addToken(TokenType::STRING);
}

// Read continuous digits for Integers
void Lexer::number() {
    while (std::isdigit(peek())) advance();
    addToken(TokenType::NUMBER);
}

// Read continuous letters/numbers for Identifiers or Keywords
void Lexer::identifier() {
    while (std::isalnum(peek()) || peek() == '_') advance();

    std::string text = source.substr(start, current - start);
    TokenType type = TokenType::IDENTIFIER;
    
    // Check if the word is a reserved keyword
    auto it = keywords.find(text);
    if (it != keywords.end()) {
        type = it->second;
    }

    addToken(type);
}

// --- UTILITY HELPER FUNCTIONS ---

bool Lexer::isAtEnd() {
    return current >= source.length();
}

char Lexer::advance() {
    return source[current++];
}

// Conditionally advance if the next char matches
bool Lexer::match(char expected) {
    if (isAtEnd() || source[current] != expected) return false;
    current++;
    return true;
}

// Look at current char without consuming it
char Lexer::peek() {
    if (isAtEnd()) return '\0';
    return source[current];
}

void Lexer::addToken(TokenType type) {
    std::string text = source.substr(start, current - start);
    tokens.push_back({type, text, line});
}