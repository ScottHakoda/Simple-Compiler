#include "StateMachine.h"
#include "debug.h"

StateMachineClass::StateMachineClass() {
	mCurrentState = START_STATE;

	// Initialize the values of mLegalMoves
	for (int i = 0; i < LAST_STATE; i++) {
		for (int j = 0; j < LAST_CHAR; j++) {
			mLegalMoves[i][j] = CANTMOVE_STATE;
		}
	}

	mLegalMoves[START_STATE][EOF_CHAR] = EOF_STATE;
	mLegalMoves[START_STATE][WHITESPACE_CHAR] = START_STATE;
	mLegalMoves[START_STATE][RETURN_CHAR] = START_STATE;

	mLegalMoves[START_STATE][DIGIT_CHAR] = INTEGER_STATE;
	mLegalMoves[INTEGER_STATE][DIGIT_CHAR] = INTEGER_STATE;
	mLegalMoves[START_STATE][LETTER_CHAR] = IDENTIFIER_STATE;
	mLegalMoves[IDENTIFIER_STATE][LETTER_CHAR] = IDENTIFIER_STATE;
	mLegalMoves[IDENTIFIER_STATE][DIGIT_CHAR] = IDENTIFIER_STATE;
	mLegalMoves[IDENTIFIER_STATE][UNDERSCORE_CHAR] = IDENTIFIER_STATE;
	
	mLegalMoves[START_STATE][SEMICOLON_CHAR] = SEMICOLON_STATE;
	mLegalMoves[START_STATE][LPAREN_CHAR] = LPAREN_STATE;
	mLegalMoves[START_STATE][RPAREN_CHAR] = RPAREN_STATE;
	mLegalMoves[START_STATE][LCURLY_CHAR] = LCURLY_STATE;
	mLegalMoves[START_STATE][RCURLY_CHAR] = RCURLY_STATE;

	mLegalMoves[START_STATE][LESS_CHAR] = LESS_STATE;
	mLegalMoves[LESS_STATE][LESS_CHAR] = INSERTION_STATE;
	mLegalMoves[LESS_STATE][ASSIGNMENT_CHAR] = LESSEQUAL_STATE;
	mLegalMoves[START_STATE][GREATER_CHAR] = GREATER_STATE;
	mLegalMoves[GREATER_STATE][ASSIGNMENT_CHAR] = GREATEREQUAL_STATE;
	mLegalMoves[START_STATE][EXCLAMATION_CHAR] = NOT_STATE;
	mLegalMoves[NOT_STATE][ASSIGNMENT_CHAR] = NOTEQUAL_STATE;

	mLegalMoves[START_STATE][AMPERSAND_CHAR] = BITWISE_AND_STATE;
	mLegalMoves[BITWISE_AND_STATE][AMPERSAND_CHAR] = AND_STATE;
	mLegalMoves[START_STATE][PIPE_CHAR] = BITWISE_OR_STATE;
	mLegalMoves[BITWISE_OR_STATE][PIPE_CHAR] = OR_STATE;
	
	mLegalMoves[START_STATE][ASSIGNMENT_CHAR] = ASSIGNMENT_STATE;
	mLegalMoves[ASSIGNMENT_STATE][ASSIGNMENT_CHAR] = EQUAL_STATE;
	mLegalMoves[START_STATE][PLUS_CHAR] = PLUS_STATE;
	mLegalMoves[PLUS_STATE][ASSIGNMENT_CHAR] = PLUSEQUAL_STATE;
	mLegalMoves[START_STATE][MINUS_CHAR] = MINUS_STATE;
	mLegalMoves[MINUS_STATE][ASSIGNMENT_CHAR] = MINUSEQUAL_STATE;
	mLegalMoves[START_STATE][STAR_CHAR] = MULTIPLY_STATE;
	mLegalMoves[START_STATE][FORWARDSLASH_CHAR] = DIVIDE_STATE;
	mLegalMoves[START_STATE][MODULUS_CHAR] = MODULUS_STATE;

	mLegalMoves[DIVIDE_STATE][FORWARDSLASH_CHAR] = LINECOMMENT_STATE;
	for (int i = 0; i < LAST_CHAR; i++) {
		mLegalMoves[LINECOMMENT_STATE][i] = LINECOMMENT_STATE;
	}
	mLegalMoves[LINECOMMENT_STATE][RETURN_CHAR] = START_STATE;
	mLegalMoves[LINECOMMENT_STATE][EOF_CHAR] = EOF_STATE;
	mLegalMoves[DIVIDE_STATE][STAR_CHAR] = BLOCKCOMMENT1_STATE;
	for (int i = 0; i < LAST_CHAR; i++) {
		mLegalMoves[BLOCKCOMMENT1_STATE][i] = BLOCKCOMMENT1_STATE;
	}
	mLegalMoves[BLOCKCOMMENT1_STATE][STAR_CHAR] = BLOCKCOMMENT2_STATE;
	for (int i = 0; i < LAST_CHAR; i++) {
		mLegalMoves[BLOCKCOMMENT2_STATE][i] = BLOCKCOMMENT1_STATE;
	}
	mLegalMoves[BLOCKCOMMENT2_STATE][STAR_CHAR] = BLOCKCOMMENT2_STATE;
	mLegalMoves[BLOCKCOMMENT2_STATE][FORWARDSLASH_CHAR] = START_STATE;

	
	// Initialize the values of mCorrespondingTokenTypes
	for (int i = 0; i < LAST_STATE; i++) {
		mCorrespondingTokenTypes[i] = BAD_TOKEN;
	}

	mCorrespondingTokenTypes[EOF_STATE] = EOF_TOKEN;
	mCorrespondingTokenTypes[INTEGER_STATE] = INTEGER_TOKEN;
	mCorrespondingTokenTypes[IDENTIFIER_STATE] = IDENTIFIER_TOKEN;
	mCorrespondingTokenTypes[INSERTION_STATE] = INSERTION_TOKEN;
	mCorrespondingTokenTypes[ASSIGNMENT_STATE] = ASSIGNMENT_TOKEN;
	mCorrespondingTokenTypes[PLUS_STATE] = PLUS_TOKEN;
	mCorrespondingTokenTypes[MINUS_STATE] = MINUS_TOKEN;
	mCorrespondingTokenTypes[MULTIPLY_STATE] = STAR_TOKEN;
	mCorrespondingTokenTypes[DIVIDE_STATE] = DIVIDE_TOKEN;
	mCorrespondingTokenTypes[MODULUS_STATE] = MODULUS_TOKEN;
	mCorrespondingTokenTypes[PLUSEQUAL_STATE] = PLUSEQUAL_TOKEN;
	mCorrespondingTokenTypes[MINUSEQUAL_STATE] = MINUSEQUAL_TOKEN;
	mCorrespondingTokenTypes[EQUAL_STATE] = EQUAL_TOKEN;
	mCorrespondingTokenTypes[NOTEQUAL_STATE] = NOTEQUAL_TOKEN;
	mCorrespondingTokenTypes[LESS_STATE] = LESS_TOKEN;
	mCorrespondingTokenTypes[LESSEQUAL_STATE] = LESSEQUAL_TOKEN;
	mCorrespondingTokenTypes[GREATER_STATE] = GREATER_TOKEN;
	mCorrespondingTokenTypes[GREATEREQUAL_STATE] = GREATEREQUAL_TOKEN;
	mCorrespondingTokenTypes[AND_STATE] = AND_TOKEN;
	mCorrespondingTokenTypes[OR_STATE] = OR_TOKEN;
	mCorrespondingTokenTypes[SEMICOLON_STATE] = SEMICOLON_TOKEN;
	mCorrespondingTokenTypes[LPAREN_STATE] = LPAREN_TOKEN;
	mCorrespondingTokenTypes[RPAREN_STATE] = RPAREN_TOKEN;
	mCorrespondingTokenTypes[LCURLY_STATE] = LCURLY_TOKEN;
	mCorrespondingTokenTypes[RCURLY_STATE] = RCURLY_TOKEN;

	MSG("State machine initialized.");

}

MachineState StateMachineClass::UpdateState(char currentCharacter, TokenType& previousTokenType) {
	CharacterType charType = BAD_CHAR;

	if (currentCharacter == EOF) {
		charType = EOF_CHAR;
	}
	else if (isspace(static_cast<unsigned char>(currentCharacter)) && currentCharacter != '\n') { //isspace(static_cast<unsigned char>(currentCharacter))
		charType = WHITESPACE_CHAR;
	}
	else if (currentCharacter == '\n') {
		charType = RETURN_CHAR;
	}
	else if (isalpha(static_cast<unsigned char>(currentCharacter))) { //isalpha(static_cast<unsigned char>(currentCharacter))
		charType = LETTER_CHAR;
	}
	else if (isdigit(static_cast<unsigned char>(currentCharacter))) { //isdigit(static_cast<unsigned char>(currentCharacter))
		charType = DIGIT_CHAR;
	}
	else if (currentCharacter == '_') {
		charType = UNDERSCORE_CHAR;
	}
	else if (currentCharacter == '=') {
		charType = ASSIGNMENT_CHAR;
	}
	else if (currentCharacter == '+') {
		charType = PLUS_CHAR;
	}
	else if (currentCharacter == '-') {
		charType = MINUS_CHAR;
	}
	else if (currentCharacter == '*') {
		charType = STAR_CHAR;
	}
	else if (currentCharacter == '/') {
		charType = FORWARDSLASH_CHAR;
	}
	else if (currentCharacter == '%') {
		charType = MODULUS_CHAR;
	}
	else if (currentCharacter == '<') {
		charType = LESS_CHAR;
	}
	else if (currentCharacter == '>') {
		charType = GREATER_CHAR;
	}
	else if (currentCharacter == '!') {
		charType = EXCLAMATION_CHAR;
	}
	else if (currentCharacter == '&') {
		charType = AMPERSAND_CHAR;
	}
	else if (currentCharacter == '|') {
		charType = PIPE_CHAR;
	}
	else if (currentCharacter == ';') {
		charType = SEMICOLON_CHAR;
	}
	else if (currentCharacter == '(') {
		charType = LPAREN_CHAR;
	}
	else if (currentCharacter == ')') {
		charType = RPAREN_CHAR;
	}
	else if (currentCharacter == '{') {
		charType = LCURLY_CHAR;
	}
	else if (currentCharacter == '}') {
		charType = RCURLY_CHAR;
	}

	MSG("Current character: '" << currentCharacter << "', Character type: " << charType << ", Current state: " << mCurrentState);

	previousTokenType = mCorrespondingTokenTypes[mCurrentState];
	mCurrentState = mLegalMoves[mCurrentState][charType];
	return mCurrentState; 
}