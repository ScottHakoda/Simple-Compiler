#include "Token.h"
#include "debug.h"

const std::string gTokenTypeNames[] = {
"VOID", "MAIN", "INT", "COUT", "IF", "WHILE", "ENDL",
"INSERTION", "ASSIGNMENT", "PLUS", "MINUS", "STAR", "DIVIDE", "MODULUS", "PLUSEQUAL", "MINUSEQUAL",
"LESS", "LESSEQUAL", "GREATER", "GREATEREQUAL", "EQUAL", "NOTEQUAL",
"AND", "OR",
"SEMICOLON", "LPAREN", "RPAREN", "LCURLY", "RCURLY",
"IDENTIFIER", "INTEGER",
"BAD", "EOF"
};

void TokenTypeSync()
{
	if (EOF_TOKEN + 1 != sizeof(gTokenTypeNames) / sizeof(gTokenTypeNames[0])) {
		std::cout << "TokenType and gTokenTypeNames are out of sync!" << std::endl;
	}
}

TokenClass::TokenClass(TokenType type, const std::string& lexeme): mType(type), mLexeme(lexeme)
{
	// Check for reserved words:
	if (lexeme == "void")
		mType = VOID_TOKEN;
	else if (lexeme == "main")
		mType = MAIN_TOKEN;
	else if (lexeme == "int")
		mType = INT_TOKEN;
	else if (lexeme == "cout")
		mType = COUT_TOKEN;
	else if (lexeme == "if")
		mType = IF_TOKEN;
	else if (lexeme == "while")
		mType = WHILE_TOKEN;
	else if (lexeme == "endl")
		mType = ENDL_TOKEN;

	MSG("Creating token of type " << GetTokenTypeName() << " with lexeme \"" << lexeme << "\"");
}

std::ostream& operator<<(std::ostream& out, const TokenClass& tc)
{
	out << "Token type:" << tc.GetTokenType() << ", Token name:" << tc.GetTokenTypeName() << ", Lexeme:" << tc.GetLexeme();
	return out;
}