#include "Scanner.h"
#include "debug.h"

ScannerClass::ScannerClass(const std::string& fileName) : mLineNumber(1) {
	mFin.open(fileName.c_str(), std::ios::binary);

	if (!mFin) {
		std::cerr << "Error opening input file " << fileName;
		std::exit(1);
	}

	MSG("Scanner initialized with file " << fileName);
}

ScannerClass::~ScannerClass() {
	if (mFin.is_open()) {
		mFin.close();
	}
}

TokenClass ScannerClass::GetNextToken() {
	StateMachineClass stateMachine;
	std::string lexeme;
	MachineState currentState;
	TokenType previousTokenType;

	do
	{
		int ch = mFin.get();
		char c = static_cast<char>(ch);
		lexeme += c;

		currentState = stateMachine.UpdateState(c, previousTokenType);
		if (currentState == START_STATE || currentState == EOF_STATE) {
			lexeme = "";
		}

		if (c == '\n' && currentState != CANTMOVE_STATE) {
			++mLineNumber;
		}

	} while (currentState != CANTMOVE_STATE);

	if (previousTokenType == BAD_TOKEN)
	{
		std::cerr << "Error. BAD_TOKEN from lexeme " << lexeme;
		std::exit(1);
	}

	lexeme.pop_back();
	mFin.unget();

	MSG("Returning token of type " << TokenClass::GetTokenTypeName(previousTokenType) << " with lexeme \"" << lexeme << "\"");

	TokenClass tc(previousTokenType, lexeme);
	return tc;

}

TokenClass ScannerClass::PeekNextToken() {
	std::streampos oldPosition = mFin.tellg();
	int oldLineNumber = mLineNumber;
	TokenClass tc = GetNextToken();
	if (!mFin) { // if we triggered EOF, then seekg doesn't work,
		mFin.clear(); // unless we first clear()
	}
	mFin.seekg(oldPosition);
	mLineNumber = oldLineNumber;
	return tc;
}
