#pragma once
#include <string>
#include <vector>
#include "Symbol.h"
#include "Instructions.h"

// Forward Declarations
class Node;
class StartNode;
class ProgramNode;
class BlockNode;
class StatementGroupNode;
class StatementNode;
class IdentifierNode;
class ExpressionNode;


class Node {
public:
	virtual ~Node() {};
	virtual void Interpret() = 0;
	virtual void Code(InstructionsClass &machineCode) = 0;
};

class StartNode : public Node {
public:
	StartNode(ProgramNode* programNode);
	~StartNode();
	void Interpret() override;
	void Code(InstructionsClass &machineCode) override;
	// Getter for ProgramNode for testing purposes (delete after testing)
	ProgramNode* GetProgramNode() const { return mProgramNode; }
private:
	ProgramNode* mProgramNode;
};

class ProgramNode : public Node {
public:
	ProgramNode(BlockNode* blockNode);
	~ProgramNode();
	void Interpret() override;
	void Code(InstructionsClass &machineCode) override;
	// Getter for BlockNode for testing purposes (delete after testing)
	BlockNode* GetBlockNode() const { return mBlockNode; }
private:
	BlockNode* mBlockNode;
};

class StatementGroupNode : public Node {
public:
	/*StatementGroupNode(StatementNode* statementNode);*/
	~StatementGroupNode();
	void AddStatement(StatementNode* statementNode);
	void Interpret() override;
	void Code(InstructionsClass &machineCode) override;

	// Getter for StatementNodes for testing purposes (delete after testing)
	const std::vector<StatementNode*>& GetStatementNodes() const { return mStatementNodes; }
private:
	std::vector<StatementNode*> mStatementNodes;
};

class StatementNode : public Node {
public:
	virtual ~StatementNode() {};

};

class BlockNode : public StatementNode {
public:
	BlockNode(StatementGroupNode* statementGroupNode);
	~BlockNode();
	void Interpret() override;
	void Code(InstructionsClass &machineCode) override;
	// Getter for StatementGroupNode for testing purposes (delete after testing)
	StatementGroupNode* GetStatementGroupNode() const { return mStatementGroupNode; }
private:
	StatementGroupNode* mStatementGroupNode;
};

class DeclarationStatementNode : public StatementNode {
public:
	DeclarationStatementNode(IdentifierNode* identifierNode);
	~DeclarationStatementNode();
	void Interpret() override;
	void Code(InstructionsClass &machineCode) override;
	// Getter for IdentifierNode for testing purposes (delete after testing)
	IdentifierNode* GetIdentifierNode() const { return mIdentifierNode; }
private:
	IdentifierNode* mIdentifierNode;
};

class AssignmentStatementNode : public StatementNode {
public:
	AssignmentStatementNode(IdentifierNode* identifierNode, ExpressionNode* expressionNode);
	~AssignmentStatementNode();
	void Interpret() override;
	void Code(InstructionsClass &machineCode) override;
	// Getters for IdentifierNode and ExpressionNode for testing purposes (delete after testing)
	IdentifierNode* GetIdentifierNode() const { return mIdentifierNode; }
	ExpressionNode* GetExpressionNode() const { return mExpressionNode; }
protected:
	IdentifierNode* mIdentifierNode;
	ExpressionNode* mExpressionNode;
};

class CoutStatementNode : public StatementNode {
public:
	CoutStatementNode(std::vector<ExpressionNode*> expressionNodes);
	~CoutStatementNode();
	void Interpret() override;
	void Code(InstructionsClass &machineCode) override;
	// Getter for ExpressionNode for testing purposes (delete after testing)
	const std::vector<ExpressionNode*>& GetExpressionNodes() const { return mExpressionNodes; }
private:
	std::vector<ExpressionNode*> mExpressionNodes;
};

class IfStatementNode : public StatementNode {
public:
	IfStatementNode(ExpressionNode* expressionNode, StatementNode* statementNode);
	~IfStatementNode();
	void Interpret() override;
	void Code(InstructionsClass &machineCode) override;
private:
	ExpressionNode* mExpressionNode;
	StatementNode* mStatementNode;
};

class WhileStatementNode : public StatementNode {
public:
	WhileStatementNode(ExpressionNode* expressionNode, StatementNode* statementNode);
	~WhileStatementNode();
	void Interpret() override;
	void Code(InstructionsClass &machineCode) override;
private:
	ExpressionNode* mExpressionNode;
	StatementNode* mStatementNode;
};

class ExpressionNode {
public:
	virtual int Evaluate()=0;
	virtual ~ExpressionNode() {};
	virtual void CodeEvaluate(InstructionsClass &machineCode)=0;
};

class IntegerNode : public ExpressionNode {
public:
	IntegerNode(int value);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
private:
	int mValue;
};

class IdentifierNode : public ExpressionNode {
public:
	IdentifierNode(const std::string& label, SymbolTableClass* symTable);
	void DeclareVariable();
	void SetValue(int value);
	int GetIndex();
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
	// Getters for label and symbol table for testing purposes (delete after testing)
	const std::string& GetLabel() const { return mLabel; }
private:
	std::string mLabel;
	SymbolTableClass* mSymTable;
};

class BinaryOperatorNode : public ExpressionNode {
public:
	BinaryOperatorNode(ExpressionNode* left, ExpressionNode* right);
	virtual ~BinaryOperatorNode();
	// Getters for left and right ExpressionNodes for testing purposes (delete after testing)
	ExpressionNode* GetLeft() const { return mLeft; }
	ExpressionNode* GetRight() const { return mRight; }
protected:
	ExpressionNode* mLeft;
	ExpressionNode* mRight;
};


class PlusNode : public BinaryOperatorNode {
public:
	PlusNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};
class PlusEqualsStatementNode : public AssignmentStatementNode {
public:
	PlusEqualsStatementNode(IdentifierNode* identifierNode, ExpressionNode* expressionNode);
	void Interpret() override;
	void Code(InstructionsClass &machineCode) override;
};

class MinusNode : public BinaryOperatorNode {
public:
	MinusNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};
class MinusEqualsStatementNode : public AssignmentStatementNode {
public:	
	MinusEqualsStatementNode(IdentifierNode* identifierNode, ExpressionNode* expressionNode);
	void Interpret() override;
	void Code(InstructionsClass &machineCode) override;
};

class TimesNode : public BinaryOperatorNode {
public:
	TimesNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};

class DivideNode : public BinaryOperatorNode {
public:
	DivideNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};


class LessNode : public BinaryOperatorNode {
public:
	LessNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};

class LessEqualNode : public BinaryOperatorNode {
public:
	LessEqualNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};

class GreaterNode : public BinaryOperatorNode {
public:
	GreaterNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};

class GreaterEqualNode : public BinaryOperatorNode {
public:
	GreaterEqualNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};

class EqualNode : public BinaryOperatorNode {
public:
	EqualNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};

class NotEqualNode : public BinaryOperatorNode {
public:
	NotEqualNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};

class AndNode : public BinaryOperatorNode {
public:
	AndNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};

class OrNode : public BinaryOperatorNode {
public:
	OrNode(ExpressionNode* left, ExpressionNode* right);
	int Evaluate() override;
	void CodeEvaluate(InstructionsClass &machineCode) override;
};