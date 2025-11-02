#pragma once
#include "lexer.h"
#include "ast.h"

class Parser {
private:
    Lexer &lexer;
public:
    Parser(Lexer &lexer) : lexer(lexer) {
        Advance();
    }
    std::shared_ptr<Program> ParseProgram();
private:
    std::vector<std::shared_ptr<AstNode>> ParseDecl();
    std::shared_ptr<AstNode> ParseExpr();
    std::shared_ptr<AstNode> ParseTerm();
    std::shared_ptr<AstNode> ParseFactor();

    // consumer Token
    // 验证当前 token是否是该类型
    bool Expect(TokenType tokenType);
    // 检测并消费
    bool Consume(TokenType tokenType);
    // 前进一个token
    void Advance();

    Token tok;
};