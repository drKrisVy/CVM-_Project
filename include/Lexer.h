#pragma once

#include <string>
#include <vector>
#include <unordered_map>

// These represent every possible "word" or "symbol" in your custom language
enum class TokenType {
    // Single-character tokens
    PLUS, MINUS, STAR, SLASH, EQUAL, LESS,
    LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE, SEMICOLON,
    
    // Double-character tokens
    EQUAL_EQUAL, // ==
    
    // Literals
    IDENTIFIER, NUMBER, STRING, // <-- NEW: Added STRING
    
    // Keywords (Based strictly on your project scope)
    LET, IF, ELSE, WHILE, PRINT, INPUT, TRUE_LITERAL, FALSE_LITERAL,
    
    END_OF_FILE, ERROR_TOKEN
};

// The Token struct holds the type and the actual string text
struct Token {
    TokenType type;
    std::string lexeme;
    int line;
};

class Lexer {
public:
    Lexer(const std::string& source);
    std::vector<Token> scanTokens();

private:
    std::string source;
    std::vector<Token> tokens;
    
    // State tracking pointers
    int start = 0;
    int current = 0;
    int line = 1;

    // A map to quickly look up if a string is a keyword
    std::unordered_map<std::string, TokenType> keywords;

    // Helper functions
    void scanToken();
    void addToken(TokenType type);
    
    bool isAtEnd();
    char advance();
    bool match(char expected);
    char peek();
    
    void number();
    void identifier();
    void stringLiteral(); // <-- NEW: Function to read strings
};