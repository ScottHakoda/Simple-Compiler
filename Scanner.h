#pragma once
#include <fstream>
#include <string>
#include "Token.h"
#include "StateMachine.h"


class ScannerClass {
public:
	ScannerClass(const std::string& fileName);
	~ScannerClass();
	TokenClass GetNextToken();
	int GetLineNumber() const { return mLineNumber; };
	TokenClass PeekNextToken();
private:
	std::ifstream mFin;
	int mLineNumber;
};