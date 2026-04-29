#include "Symbol.h"
#include <iostream>

bool SymbolTableClass::Exists(const std::string& s)
{
	if (GetIndex(s) != -1) {
		return true;
	} else {
		return false;
	}
}

void SymbolTableClass::AddEntry(const std::string& s)
{
	if (Exists(s)) {
		std::cout << "Error: Variable \"" << s << "\" already exists in the symbol table." << std::endl;
		exit(1);
	}

	Variable newVariable;
	newVariable.mLabel = s;
	newVariable.mValue = 0; // default value

	mTable.push_back(newVariable);
}

int SymbolTableClass::GetValue(const std::string& s)
{
	int index = GetIndex(s);
	if (index != -1) {
		return mTable[index].mValue;
	}
	else {
		std::cout << "Error: Variable \"" << s << "\" does not exist in the symbol table." << std::endl;
		exit(1);
	}
}

void SymbolTableClass::SetValue(const std::string& s, int v)
{
	int index = GetIndex(s);
	if (index != -1) {
		mTable[index].mValue = v;
		return;
	}
	else {
		std::cout << "Error: Variable \"" << s << "\" does not exist in the symbol table." << std::endl;
		exit(1);
	}
}

int SymbolTableClass::GetIndex(const std::string& s)
{
	for (size_t i = 0; i < mTable.size(); i++) {
		if (mTable[i].mLabel == s) {
			return static_cast<int>(i);
		}
	}
	return -1;
}

size_t SymbolTableClass::GetCount()
{
	return mTable.size();
}