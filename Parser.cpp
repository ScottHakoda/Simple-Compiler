#include "debug.h"
#include "Parser.h"

ParserClass::ParserClass(ScannerClass* scanner, SymbolTableClass* symTable) {
	mScanner = scanner;
	mSymTable = symTable;
}

StartNode* ParserClass::Start() {
	ProgramNode* pn = Program();
	Match(EOF_TOKEN);
	StartNode* sn = new StartNode(pn);
	return sn;
}

TokenClass ParserClass::Match(TokenType expectedType) {
	TokenClass currentToken = mScanner->GetNextToken();
	if (currentToken.GetTokenType() != expectedType)
	{
		std::cerr << "Error at line " << mScanner->GetLineNumber()
			<< " in ParserClass::Match. Expected token type "
			<< TokenClass::GetTokenTypeName(expectedType)
			<< ", but got type " << currentToken.GetTokenTypeName()
			<< " (lexeme: \"" << currentToken.GetLexeme() << "\")"
			<< std::endl;
		exit(1);
	}
	MSG("\tSuccessfully matched Token Type: " <<
		currentToken.GetTokenTypeName() << ". Lexeme: \"" <<
		currentToken.GetLexeme() << "\"");
	return currentToken; // the one we just processed
}

ProgramNode* ParserClass::Program() {
	
	Match(VOID_TOKEN);
	Match(MAIN_TOKEN);
	Match(LPAREN_TOKEN);
	Match(RPAREN_TOKEN);
	BlockNode* bn = Block();
	ProgramNode* pn = new ProgramNode(bn);
	return pn;
}

BlockNode* ParserClass::Block() {
	Match(LCURLY_TOKEN);
	StatementGroupNode* sgn = StatementGroup();
	Match(RCURLY_TOKEN);
	BlockNode* bn = new BlockNode(sgn);
	return bn;
}

StatementGroupNode* ParserClass::StatementGroup() {
	StatementGroupNode* sgn = new StatementGroupNode();
	while (StatementNode* sn = Statement()) {
		sgn->AddStatement(sn);
	}
	return sgn;
}

StatementNode* ParserClass::Statement() {
	TokenType nextTokenType = mScanner->PeekNextToken().GetTokenType();
	if (nextTokenType == INT_TOKEN) {
		DeclarationStatementNode* dsn = DeclarationStatement();
		return dsn;
	}
	else if (nextTokenType == IDENTIFIER_TOKEN) {
		AssignmentStatementNode* asn = AssignmentStatement();
		return asn;
	}
	else if (nextTokenType == COUT_TOKEN) {
		CoutStatementNode* csn = CoutStatement();
		return csn;
	}
	else if (nextTokenType == LCURLY_TOKEN) {
		BlockNode* bn = Block();
		return bn;
	}
	else if (nextTokenType == IF_TOKEN) {
		IfStatementNode* ifsn = IfStatement();
		return ifsn;
	}
	else if (nextTokenType == WHILE_TOKEN) {
		WhileStatementNode* wsn = WhileStatement();
		return wsn;
	}
	else {
		return NULL;
	}
}

DeclarationStatementNode* ParserClass::DeclarationStatement() {
	Match(INT_TOKEN);
	IdentifierNode* in = Identifier();
	Match(SEMICOLON_TOKEN);
	DeclarationStatementNode* dsn = new DeclarationStatementNode(in);
	return dsn;
}

AssignmentStatementNode* ParserClass::AssignmentStatement() {
	IdentifierNode* in = Identifier();
	TokenType nextTokenType = mScanner->PeekNextToken().GetTokenType();

	if (nextTokenType == ASSIGNMENT_TOKEN) {
		Match(ASSIGNMENT_TOKEN);
		ExpressionNode* en = Expression();
		Match(SEMICOLON_TOKEN);
		AssignmentStatementNode* asn = new AssignmentStatementNode(in, en);
		return asn;
	}
	else if (nextTokenType == PLUSEQUAL_TOKEN) {
		Match(PLUSEQUAL_TOKEN);
		ExpressionNode* en = Expression();
		Match(SEMICOLON_TOKEN);
		PlusEqualsStatementNode* pesn = new PlusEqualsStatementNode(in, en);
		return pesn;
	}
	else if (nextTokenType == MINUSEQUAL_TOKEN) {
		Match(MINUSEQUAL_TOKEN);
		ExpressionNode* en = Expression();
		Match(SEMICOLON_TOKEN);
		MinusEqualsStatementNode* mesn = new MinusEqualsStatementNode(in, en);
		return mesn;
	}
	else {
		std::cerr << "Error at line " << mScanner->GetLineNumber()
			<< " in ParserClass::AssignmentStatement. Expected token type ASSIGNMENT_TOKEN, PLUSEQUAL_TOKEN, or MINUSEQUAL_TOKEN but got "
			<< mScanner->PeekNextToken().GetTokenTypeName() << std::endl;
		exit(1);
	}
}

CoutStatementNode* ParserClass::CoutStatement() {
	Match(COUT_TOKEN);
	std::vector<ExpressionNode*> expressionNodes;

	Match(INSERTION_TOKEN);
	TokenType nextTokenType = mScanner->PeekNextToken().GetTokenType();
	if (nextTokenType == ENDL_TOKEN) {
		Match(ENDL_TOKEN);
		expressionNodes.push_back(NULL);
	} else {
		expressionNodes.push_back(Expression());
	}

	while (mScanner->PeekNextToken().GetTokenType() == INSERTION_TOKEN) {
		Match(INSERTION_TOKEN);
		nextTokenType = mScanner->PeekNextToken().GetTokenType();
		if (nextTokenType == ENDL_TOKEN) {
			Match(ENDL_TOKEN);
			expressionNodes.push_back(NULL);
		} else {
			expressionNodes.push_back(Expression());
		}
	}
	
	Match(SEMICOLON_TOKEN);
	CoutStatementNode* csn = new CoutStatementNode(expressionNodes);
	return csn;
}

IfStatementNode* ParserClass::IfStatement() {
	Match(IF_TOKEN);
	Match(LPAREN_TOKEN);
	ExpressionNode* en = Expression();
	Match(RPAREN_TOKEN);
	StatementNode* sn = Statement();
	IfStatementNode* ifsn = new IfStatementNode(en, sn);
	return ifsn;
}

WhileStatementNode* ParserClass::WhileStatement() {
	Match(WHILE_TOKEN);
	Match(LPAREN_TOKEN);
	ExpressionNode* en = Expression();
	Match(RPAREN_TOKEN);
	StatementNode* sn = Statement();
	WhileStatementNode* wsn = new WhileStatementNode(en, sn);
	return wsn;
}

ExpressionNode* ParserClass::Expression() {
	ExpressionNode* en = AndOr();
	return en;
}

ExpressionNode* ParserClass::AndOr()
{
	ExpressionNode* current = Relational();
	// Handle the optional tail:
	TokenType tt = mScanner->PeekNextToken().GetTokenType();
	if (tt == AND_TOKEN)
	{
		Match(tt);
		current = new AndNode(current, Relational());
	}
	else if (tt == OR_TOKEN)
	{
		Match(tt);
		current = new OrNode(current, Relational());
	}
	return current;
}

ExpressionNode* ParserClass::Relational()
{
	ExpressionNode* current = PlusMinus();
	// Handle the optional tail:
	TokenType tt = mScanner->PeekNextToken().GetTokenType();
	if (tt == LESS_TOKEN)
	{
		Match(tt);
		current = new LessNode(current, PlusMinus());
	}
	else if (tt == LESSEQUAL_TOKEN)
	{
		Match(tt);
		current = new LessEqualNode(current, PlusMinus());
	}
	else if (tt == GREATER_TOKEN)
	{
		Match(tt);
		current = new GreaterNode(current, PlusMinus());
	}
	else if (tt == GREATEREQUAL_TOKEN)
	{
		Match(tt);
		current = new GreaterEqualNode(current, PlusMinus());
	}
	else if (tt == EQUAL_TOKEN)
	{
		Match(tt);
		current = new EqualNode(current, PlusMinus());
	}
	else if (tt == NOTEQUAL_TOKEN)
	{
		Match(tt);
		current = new NotEqualNode(current, PlusMinus());
	}
	return current;
}

ExpressionNode* ParserClass::PlusMinus()
{
	ExpressionNode* current = TimesDivide();
	while (true)
	{
		TokenType tt = mScanner->PeekNextToken().GetTokenType();
		if (tt == PLUS_TOKEN)
		{
			Match(tt);
			current = new PlusNode(current, TimesDivide());
		}
		else if (tt == MINUS_TOKEN)
		{
			Match(tt);
			current = new MinusNode(current, TimesDivide());
		}
		else
		{
			return current;
		}
	}
}

ExpressionNode* ParserClass::TimesDivide()
{
	ExpressionNode* current = Factor();
	while (true)
	{
		TokenType tt = mScanner->PeekNextToken().GetTokenType();
		if (tt == STAR_TOKEN)
		{
			Match(tt);
			current = new TimesNode(current, Factor());
		}
		else if (tt == DIVIDE_TOKEN)
		{
			Match(tt);
			current = new DivideNode(current, Factor());
		}
		else
		{
			return current;
		}
	}
}

ExpressionNode* ParserClass::Factor()
{
	TokenType tt = mScanner->PeekNextToken().GetTokenType();
	if (tt == IDENTIFIER_TOKEN)
	{
		IdentifierNode* in = Identifier();
		return in;
	}
	else if (tt == INTEGER_TOKEN)
	{
		IntegerNode* in = Integer();
		return in;
	}
	else if (tt == LPAREN_TOKEN)
	{
		Match(LPAREN_TOKEN);
		ExpressionNode* en = Expression();
		Match(RPAREN_TOKEN);
		return en;
	}
	else
	{
		std::cerr << "Error at line " << mScanner->GetLineNumber()
			<< " in ParserClass::Factor. Unexpected token type "
			<< mScanner->PeekNextToken().GetTokenTypeName()
			<< " (lexeme: \"" << mScanner->PeekNextToken().GetLexeme() << "\")"
			<< std::endl;
		exit(1);
	}
}

IdentifierNode* ParserClass::Identifier()
{
	TokenClass token = Match(IDENTIFIER_TOKEN);
	std::string lexeme = token.GetLexeme();
	IdentifierNode* in = new IdentifierNode(lexeme, mSymTable);
	return in;
}

IntegerNode* ParserClass::Integer()
{
	TokenClass token = Match(INTEGER_TOKEN);
	int lexeme = stoi(token.GetLexeme());
	IntegerNode* in = new IntegerNode(lexeme);
	return in;
}


//MATCH RETURNS TOKEN CLASS
// CAN USE TO CREATE IDENTIFIER NODES AND INTEGER NODES IN THE FUTURE?

// if and while will be statements
// will hold an expression (0 for False and 1 for True) and statement
// make if/while node that holds the expression and statement, and then in the interpreter, evaluate the expression and if it's true, execute the statement.