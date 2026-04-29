#include "Node.h"
#include "debug.h"
#include <iostream>


StartNode::StartNode(ProgramNode *programNode) {
	mProgramNode = programNode;
	MSG("StartNode created (this=" << this << ") with ProgramNode at " << mProgramNode);
}
StartNode::~StartNode() {
	delete mProgramNode;
	MSG("StartNode destroyed (this=" << this << "), ProgramNode at " << mProgramNode << " deleted.");
}
void StartNode::Interpret() {
	mProgramNode->Interpret();
}
void StartNode::Code(InstructionsClass &machineCode) {
	mProgramNode->Code(machineCode);
}


ProgramNode::ProgramNode(BlockNode *blockNode) {
	mBlockNode = blockNode;
	MSG("ProgramNode created (this=" << this << ") with BlockNode at " << mBlockNode);
}
ProgramNode::~ProgramNode() {
	delete mBlockNode;
	MSG("ProgramNode destroyed (this=" << this << "), BlockNode at " << mBlockNode << " deleted.");
}
void ProgramNode::Interpret() {
	mBlockNode->Interpret();
}
void ProgramNode::Code(InstructionsClass &machineCode) {
	mBlockNode->Code(machineCode);
}


BlockNode::BlockNode(StatementGroupNode *statementGroupNode) {
	mStatementGroupNode = statementGroupNode;
	MSG("BlockNode created (this=" << this << ") with StatementGroupNode at " << mStatementGroupNode);
}
BlockNode::~BlockNode() {
	delete mStatementGroupNode;
	MSG("BlockNode destroyed (this=" << this << "), StatementGroupNode at " << mStatementGroupNode << " deleted.");
}
void BlockNode::Interpret() {
	mStatementGroupNode->Interpret();
}
void BlockNode::Code(InstructionsClass &machineCode) {
	mStatementGroupNode->Code(machineCode);
}


void StatementGroupNode::AddStatement(StatementNode *statementNode) {
	mStatementNodes.push_back(statementNode);
	MSG("StatementGroupNode (this=" << this << ") added StatementNode at " << statementNode);
}
StatementGroupNode::~StatementGroupNode() {
	for (StatementNode* statementNode : mStatementNodes) {
		delete statementNode;
		MSG("StatementGroupNode (this=" << this << ") destroyed StatementNode at " << statementNode << " deleted.");
	}
}
void StatementGroupNode::Interpret() {
	for (StatementNode* statementNode : mStatementNodes) {
		statementNode->Interpret();
	}
}
void StatementGroupNode::Code(InstructionsClass &machineCode) {
	for (StatementNode* statementNode : mStatementNodes) {
		statementNode->Code(machineCode);
	}
}


DeclarationStatementNode::DeclarationStatementNode(IdentifierNode *identifierNode) {
	mIdentifierNode = identifierNode;
	MSG("DeclarationStatementNode created (this=" << this << ") with IdentifierNode at " << mIdentifierNode);
}
DeclarationStatementNode::~DeclarationStatementNode() {
	delete mIdentifierNode;
	MSG("DeclarationStatementNode destroyed (this=" << this << "), IdentifierNode at " << mIdentifierNode << " deleted.");
}
void DeclarationStatementNode::Interpret() {
	mIdentifierNode->DeclareVariable();
}
void DeclarationStatementNode::Code(InstructionsClass &machineCode) {
	mIdentifierNode->DeclareVariable();
	int index = mIdentifierNode->GetIndex();
	machineCode.PushValue(0); // Initialize variable to 0
	machineCode.PopAndStore(index);
}


AssignmentStatementNode::AssignmentStatementNode(IdentifierNode *identifierNode, ExpressionNode *expressionNode) {
	mIdentifierNode = identifierNode;
	mExpressionNode = expressionNode;
	MSG("AssignmentStatementNode created (this=" << this << ") with IdentifierNode at " << mIdentifierNode << " and ExpressionNode at " << mExpressionNode);
}
AssignmentStatementNode::~AssignmentStatementNode() {
	delete mIdentifierNode;
	delete mExpressionNode;
	MSG("AssignmentStatementNode destroyed (this=" << this << "), IdentifierNode at " << mIdentifierNode << " and ExpressionNode at " << mExpressionNode << " deleted.");
}
void AssignmentStatementNode::Interpret() {
	int value = mExpressionNode->Evaluate();
	mIdentifierNode->SetValue(value);
}
void AssignmentStatementNode::Code(InstructionsClass &machineCode) {
	mExpressionNode->CodeEvaluate(machineCode); // This should leave the expression's value on the stack
	int index = mIdentifierNode->GetIndex();
	machineCode.PopAndStore(index);
}


CoutStatementNode::CoutStatementNode(std::vector<ExpressionNode*> expressionNodes) {
	mExpressionNodes = expressionNodes;
	MSG("CoutStatementNode created (this=" << this << ") with ExpressionNodes at " << mExpressionNodes.data());
}
CoutStatementNode::~CoutStatementNode() {
	for (ExpressionNode* expressionNode : mExpressionNodes) {
		delete expressionNode;
		MSG("CoutStatementNode destroyed (this=" << this << "), ExpressionNode at " << expressionNode << " deleted.");
	}
}
void CoutStatementNode::Interpret() {
	for (ExpressionNode* expressionNode : mExpressionNodes) {
		if (expressionNode == NULL) {
			std::cout << std::endl;
		} else {
			std::cout << expressionNode->Evaluate() << " ";
		}
	}
}
void CoutStatementNode::Code(InstructionsClass &machineCode) {
	for (ExpressionNode* expressionNode : mExpressionNodes) {
		if (expressionNode == NULL) {
			machineCode.WriteEndlLinux64();
		} else {
			expressionNode->CodeEvaluate(machineCode); // This should leave the expression's value on the stack
			machineCode.PopAndWrite();
		}
	}
}

IfStatementNode::IfStatementNode(ExpressionNode* expressionNode, StatementNode* statementNode) {
	mExpressionNode = expressionNode;
	mStatementNode = statementNode;
	MSG("IfStatementNode created (this=" << this << ") with ExpressionNode at " << mExpressionNode << " and StatementNode at " << mStatementNode);
}
IfStatementNode::~IfStatementNode() {
	delete mExpressionNode;
	delete mStatementNode;
	MSG("IfStatementNode destroyed (this=" << this << "), ExpressionNode at " << mExpressionNode << " and StatementNode at " << mStatementNode << " deleted.");
}
void IfStatementNode::Interpret() {
	if (mExpressionNode->Evaluate()) {
		mStatementNode->Interpret();
	}
}
void IfStatementNode::Code(InstructionsClass &machineCode) {
	mExpressionNode->CodeEvaluate(machineCode); // This should leave the expression's value on the stack
	unsigned char* skipIfZeroAddress = machineCode.SkipIfZeroStack();
	mStatementNode->Code(machineCode);
	unsigned char* afterIfAddress = machineCode.GetAddress();
	int offset = afterIfAddress - (skipIfZeroAddress + 4);
	machineCode.SetOffset(skipIfZeroAddress, offset);
}

WhileStatementNode::WhileStatementNode(ExpressionNode* expressionNode, StatementNode* statementNode) {
	mExpressionNode = expressionNode;
	mStatementNode = statementNode;
	MSG("WhileStatementNode created (this=" << this << ") with ExpressionNode at " << mExpressionNode << " and StatementNode at " << mStatementNode);
}
WhileStatementNode::~WhileStatementNode() {
	delete mExpressionNode;
	delete mStatementNode;
	MSG("WhileStatementNode destroyed (this=" << this << "), ExpressionNode at " << mExpressionNode << " and StatementNode at " << mStatementNode << " deleted.");
}
void WhileStatementNode::Interpret() {
	while (mExpressionNode->Evaluate()) {
		mStatementNode->Interpret();
	}
}
void WhileStatementNode::Code(InstructionsClass &machineCode) {
	unsigned char* startOfLoopAddress = machineCode.GetAddress();
	mExpressionNode->CodeEvaluate(machineCode); // This should leave the expression's value on the stack
	unsigned char* skipIfZeroAddress = machineCode.SkipIfZeroStack();
	mStatementNode->Code(machineCode);
	unsigned char* jumpAddress = machineCode.Jump();
	int offsetToStartOfLoop = startOfLoopAddress - (jumpAddress + 4);
	machineCode.SetOffset(jumpAddress, offsetToStartOfLoop);
	unsigned char* afterJumpAddress = machineCode.GetAddress();
	int offsetToAfterLoop = afterJumpAddress - (skipIfZeroAddress + 4);
	machineCode.SetOffset(skipIfZeroAddress, offsetToAfterLoop);
}

// void DoWhileStatementNode::Code(InstructionsClass &machineCode) {
// 	unsigned char* startOfLoopAddress = machineCode.GetAddress();
// 	mStatementNode->Code(machineCode);
// 	mExpressionNode->CodeEvaluate(machineCode); // This should leave the expression's value on the stack
// 	unsigned char* skipIfZeroAddress = machineCode.SkipIfZeroStack();
// 	int offsetToStartOfLoop = startOfLoopAddress - (skipIfZeroAddress + 4);
// 	machineCode.SetOffset(skipIfZeroAddress, offsetToStartOfLoop);
// 	// not correct?
// 	// before 
// 	// statement 
// 	// test exp 
// 	// skipifzero
// 	// a3-a2
// 	// jumpalways
// 	// a1-a3
// 	// after
// }

IntegerNode::IntegerNode(int value) {
	mValue = value;
	MSG("IntegerNode created (this=" << this << ") with value " << mValue);
}
int IntegerNode::Evaluate() {
	return mValue;
}
void IntegerNode::CodeEvaluate(InstructionsClass &machineCode) {
	machineCode.PushValue(mValue);
}


IdentifierNode::IdentifierNode(const std::string &label, SymbolTableClass *symTable) {
	mLabel = label;
	mSymTable = symTable;
	MSG("IdentifierNode created (this=" << this << ") with label " << mLabel);
}
void IdentifierNode::DeclareVariable() {
	mSymTable->AddEntry(mLabel);
}
void IdentifierNode::SetValue(int value) {
	mSymTable->SetValue(mLabel, value);
}
int IdentifierNode::GetIndex() {
	return mSymTable->GetIndex(mLabel);
}
int IdentifierNode::Evaluate() {
	return mSymTable->GetValue(mLabel);
}
void IdentifierNode::CodeEvaluate(InstructionsClass &machineCode) {
	int index = GetIndex();
	machineCode.PushVariable(index);
}


BinaryOperatorNode::BinaryOperatorNode(ExpressionNode* left, ExpressionNode* right) {
	mLeft = left;
	mRight = right;
	MSG("BinaryOperatorNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
BinaryOperatorNode::~BinaryOperatorNode() {
	delete mLeft;
	delete mRight;
	MSG("BinaryOperatorNode destroyed (this=" << this << "), left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight << " deleted.");
}


PlusNode::PlusNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("PlusNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int PlusNode::Evaluate() {
	return mLeft->Evaluate() + mRight->Evaluate();
}
void PlusNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopAddPush(); // Pops both values, adds them, and pushes result back on stack
}

PlusEqualsStatementNode::PlusEqualsStatementNode(IdentifierNode* identifierNode, ExpressionNode* expressionNode) 
	: AssignmentStatementNode(identifierNode, expressionNode) {
	MSG("PlusEqualsStatementNode created (this=" << this << ") with IdentifierNode at " << mIdentifierNode << " and ExpressionNode at " << mExpressionNode);
}
void PlusEqualsStatementNode::Interpret() {
	int value = mIdentifierNode->Evaluate() + mExpressionNode->Evaluate();
	mIdentifierNode->SetValue(value);
}
void PlusEqualsStatementNode::Code(InstructionsClass &machineCode) {
	int index = mIdentifierNode->GetIndex();
	machineCode.PushVariable(index); // Push current value of variable onto stack
	mExpressionNode->CodeEvaluate(machineCode); // This should leave expression's value on the stack
	machineCode.PopPopAddPush(); // Pops both values, adds them, and pushes result back on stack
	machineCode.PopAndStore(index); // Pop result and store back in variable
}

MinusNode::MinusNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("MinusNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int MinusNode::Evaluate() {
	return mLeft->Evaluate() - mRight->Evaluate();
}
void MinusNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopSubPush(); // Pops both values, subtracts them, and pushes result back on stack
}

MinusEqualsStatementNode::MinusEqualsStatementNode(IdentifierNode* identifierNode, ExpressionNode* expressionNode) 
	: AssignmentStatementNode(identifierNode, expressionNode) {
	MSG("MinusEqualsStatementNode created (this=" << this << ") with IdentifierNode at " << mIdentifierNode << " and ExpressionNode at " << mExpressionNode);
}
void MinusEqualsStatementNode::Interpret() {
	int value = mIdentifierNode->Evaluate() - mExpressionNode->Evaluate();
	mIdentifierNode->SetValue(value);
}
void MinusEqualsStatementNode::Code(InstructionsClass &machineCode) {
	int index = mIdentifierNode->GetIndex();
	machineCode.PushVariable(index); // Push current value of variable onto stack
	mExpressionNode->CodeEvaluate(machineCode); // This should leave expression's value on the stack
	machineCode.PopPopSubPush(); // Pops both values, subtracts them, and pushes result back on stack
	machineCode.PopAndStore(index); // Pop result and store back in variable
}

TimesNode::TimesNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("TimesNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int TimesNode::Evaluate() {
	return mLeft->Evaluate() * mRight->Evaluate();
}
void TimesNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopMulPush(); // Pops both values, multiplies them, and pushes result back on stack
}

DivideNode::DivideNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("DivideNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int DivideNode::Evaluate() {
	return mLeft->Evaluate() / mRight->Evaluate();
}
void DivideNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopDivPush(); // Pops both values, divides them, and pushes result back on stack
}

LessNode::LessNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("LessNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int LessNode::Evaluate() {
	if (mLeft->Evaluate() < mRight->Evaluate()) {
		return 1;
	} else {
		return 0;
	}
}
void LessNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopLessPush(); // Pops both values, checks if left < right, and pushes result back on stack
}


LessEqualNode::LessEqualNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("LessEqualNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int LessEqualNode::Evaluate() {
	if (mLeft->Evaluate() <= mRight->Evaluate()) {
		return 1;
	} else {
		return 0;
	}
}
void LessEqualNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopLessEqualPush(); // Pops both values, checks if left <= right, and pushes result back on stack
}

GreaterNode::GreaterNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("GreaterNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int GreaterNode::Evaluate() {
	if (mLeft->Evaluate() > mRight->Evaluate()) {
		return 1;
	} else {
		return 0;
	}
}
void GreaterNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopGreaterPush(); // Pops both values, checks if left > right, and pushes result back on stack
}


GreaterEqualNode::GreaterEqualNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("GreaterEqualNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int GreaterEqualNode::Evaluate() {
	if (mLeft->Evaluate() >= mRight->Evaluate()) {
		return 1;
	} else {
		return 0;
	}
}
void GreaterEqualNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopGreaterEqualPush(); // Pops both values, checks if left >= right, and pushes result back on stack
}

EqualNode::EqualNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("EqualNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int EqualNode::Evaluate() {
	if (mLeft->Evaluate() == mRight->Evaluate()) {
		return 1;
	} else {
		return 0;
	}
}
void EqualNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopEqualPush(); // Pops both values, checks if left == right, and pushes result back on stack
}

NotEqualNode::NotEqualNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("NotEqualNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int NotEqualNode::Evaluate() {
	if (mLeft->Evaluate() != mRight->Evaluate()) {
		return 1;
	} else {
		return 0;
	}
}
void NotEqualNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopNotEqualPush(); // Pops both values, checks if left != right, and pushes result back on stack
}

AndNode::AndNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("AndNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int AndNode::Evaluate() {
	if (mLeft->Evaluate() && mRight->Evaluate()) {
		return 1;
	} else {
		return 0;
	}
}
void AndNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopAndPush(); // Pops both values, performs logical AND, and pushes result back on stack
}

OrNode::OrNode(ExpressionNode* left, ExpressionNode* right) 
	: BinaryOperatorNode(left, right) {
	MSG("OrNode created (this=" << this << ") with left ExpressionNode at " << mLeft << " and right ExpressionNode at " << mRight);
}
int OrNode::Evaluate() {
	if (mLeft->Evaluate() || mRight->Evaluate()) {
		return 1;
	} else {
		return 0;
	}
}
void OrNode::CodeEvaluate(InstructionsClass &machineCode) {
	mLeft->CodeEvaluate(machineCode); // This should leave left value on the stack
	mRight->CodeEvaluate(machineCode); // This should leave right value on the stack
	machineCode.PopPopOrPush(); // Pops both values, performs logical OR, and pushes result back on stack
}
