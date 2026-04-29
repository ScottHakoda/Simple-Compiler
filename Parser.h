#pragma once
#include "Scanner.h"
#include "Symbol.h"
#include "Node.h"

class ParserClass {
public:
	ParserClass(ScannerClass* scanner, SymbolTableClass* symTable);
	StartNode* Start();
private:
	ScannerClass* mScanner;
	SymbolTableClass* mSymTable;

	TokenClass Match(TokenType expectedType);

	ProgramNode* Program();
	BlockNode* Block();
	StatementGroupNode* StatementGroup();
	StatementNode* Statement();
	DeclarationStatementNode* DeclarationStatement();
	AssignmentStatementNode* AssignmentStatement();
	CoutStatementNode* CoutStatement();
	IfStatementNode* IfStatement();
	WhileStatementNode* WhileStatement();
	ExpressionNode* Expression();
	ExpressionNode* AndOr();
	ExpressionNode* Relational();
	ExpressionNode* PlusMinus();
	ExpressionNode* TimesDivide();
	ExpressionNode* Factor();
	IdentifierNode* Identifier();
	IntegerNode* Integer();
};