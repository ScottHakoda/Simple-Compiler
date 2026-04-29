#include <iostream>
#ifdef _DEBUG
#include <crtdbg.h>
#endif

#include <iostream>

#include "Token.h"
#include "Scanner.h"
#include "Node.h"
#include "Parser.h"

// // Helper to write a file for testing
bool WriteTestFile(const std::string& filename, const std::string& contents) {
	std::ofstream ofs(filename);
	if (!ofs) return false;
	ofs << contents;
	return true;
}

void InterpreterTest() {
	// std::string testFile = "parser_tree_test_input.txt";
	// std::string testContents =
	// 	"void main() {\n"
	// 	"    int x;\n"
	// 	"	 int y;\n"
	// 	"    x = 2 + 3;\n"
	// 	"	 y = x * 4;\n"
	// 	"    cout << x << endl << endl << y+x << endl;\n" // should print 5, then a blank line, then 25
	// 	" 	 cout << x;\n" // should print 5
	// 	"    x += 10;\n"
	// 	"    cout << x;\n" // should print 15
	// 	"    x -= 5;\n"
	// 	"    cout << x;\n" // should print 10
	// 	"}\n";
	// WriteTestFile(testFile, testContents);

	ScannerClass scanner("code.txt");
	SymbolTableClass symTable;
	ParserClass parser(&scanner, &symTable);

	StartNode* root = parser.Start();
	std::cout << "Interpreting the parse tree...\n";
	root->Interpret();

	// std::remove(testFile.c_str());
}


void CodeAndExecute(std::string inputFile)
{
	// Create scanner, symbol table, and parser objects.
	ScannerClass scanner(inputFile);
	SymbolTableClass symbolTable;
	ParserClass parser(&scanner, &symbolTable);

	// Do the parsing, which results in a parse tree.
	StartNode * root = parser.Start();

	// Create the machine code instructions from the parse tree
	InstructionsClass machineCode;
	root->Code(machineCode);
	machineCode.Finish();
	machineCode.PrintAllMachineCodes();

	// Execute the machine code instructions previously created
	machineCode.Execute();

	// cleanup recursively
	delete root;
}

int main()
{
	InterpreterTest();
	CodeAndExecute("code.txt");
	return 0;
}

// g++ Instructions.cpp Node.cpp Parser.cpp Scanner.cpp StateMachine.cpp Symbol.cpp Token.cpp main.cpp -o compiler