#pragma once
#include <iostream>
#include <string>


enum TokenType {
	// Reserved Words:
	VOID_TOKEN, MAIN_TOKEN, INT_TOKEN, COUT_TOKEN, IF_TOKEN, WHILE_TOKEN, ENDL_TOKEN,
	// Other Operators:
	INSERTION_TOKEN, ASSIGNMENT_TOKEN, PLUS_TOKEN, MINUS_TOKEN, STAR_TOKEN, DIVIDE_TOKEN, MODULUS_TOKEN, PLUSEQUAL_TOKEN, MINUSEQUAL_TOKEN,
	LESS_TOKEN, LESSEQUAL_TOKEN, GREATER_TOKEN, GREATEREQUAL_TOKEN, EQUAL_TOKEN, NOTEQUAL_TOKEN,
	AND_TOKEN, OR_TOKEN,
	// Other Characters:
	SEMICOLON_TOKEN, LPAREN_TOKEN, RPAREN_TOKEN, LCURLY_TOKEN, RCURLY_TOKEN,
	// Other Token Types:
	IDENTIFIER_TOKEN, INTEGER_TOKEN,
	BAD_TOKEN, EOF_TOKEN
};

extern const std::string gTokenTypeNames[];

void TokenTypeSync();

class TokenClass
{
public:
	TokenClass(TokenType type, const std::string& lexeme);
	TokenType GetTokenType() const { return mType; }
	const std::string& GetTokenTypeName() const
	{
		return gTokenTypeNames[mType];
	}
	std::string GetLexeme() const { return mLexeme; }
	static const std::string& GetTokenTypeName(TokenType type)
	{
		return gTokenTypeNames[type];
	}
private:
	TokenType mType;
	std::string mLexeme;
};

std::ostream& operator<<(std::ostream& out, const TokenClass& tc);
