#include "parser.h"


std::shared_ptr<Program> Parser::ParseProgram() {
    std::vector<std::shared_ptr<AstNode>> exprVec;
    while (tok.tokenType != TokenType::eof) {
        if (tok.tokenType == TokenType::semi) {     // ； 继续前进
            Advance();
            continue;
        }
        if (tok.tokenType == TokenType::kw_int) {   // ； 变量申明处理
            const auto &exprs = ParseDecl();
            for (auto &expr : exprs) {
                exprVec.push_back(expr);
            }
        } else {                                    // 表达式处理
            auto expr = ParseExpr();
            exprVec.push_back(expr);
        }
    }
    auto program = std::make_shared<Program>();
    program->exprVec = std::move(exprVec);
    return program;
}

std::vector<std::shared_ptr<AstNode>> Parser::ParseDecl() {
    Consume(TokenType::kw_int);
    CType *baseTy = CType::GetIntTy();
    // int a,b = 3;
    // a,b = 3;
    std::vector<std::shared_ptr<AstNode>> astArr;  // 把赋值ast都存上

    int i = 0;
    while(tok.tokenType != TokenType::semi) {
        if (i++ > 0) {
            assert(Consume(TokenType::comma));
        }
        // 变量声明的节点
        auto variableDecl = std::make_shared<VariableDecl>();

        variableDecl->name = tok.content;
        variableDecl->ty = baseTy;

        astArr.push_back(variableDecl);
        
        Consume(TokenType::identifier);

        if (tok.tokenType == TokenType::equal) {
            Advance();
            llvm::StringRef name = variableDecl->name;
            auto right = ParseExpr();
            auto assignExpr = std::make_shared<AssignExpr>();
            auto left = std::make_shared<VariableAccessExpr>();
            left->name = name;
            assignExpr->left = left;
            assignExpr->right = right;

            astArr.push_back(assignExpr);
        } 
    }

    Consume(TokenType::semi);
    return astArr;
}


// 左结合，去parser trem
std::shared_ptr<AstNode> Parser::ParseExpr() {
    auto left = ParseTerm();
    while (tok.tokenType == TokenType::plus || tok.tokenType == TokenType::minus) {
        OpCode op;
        if (tok.tokenType == TokenType::plus) {
            op = OpCode::add;
        } else {
            op = OpCode::sub;
        }
        Advance();
        auto binaryExpr = std::make_shared<BinaryExpr>();
        binaryExpr->op = op;
        binaryExpr->left = left;
        binaryExpr->right = ParseTerm();

        left = binaryExpr;
    }
    return left;
}

std::shared_ptr<AstNode> Parser::ParseTerm() {
    auto left = ParseFactor();
    while (tok.tokenType == TokenType::star || tok.tokenType == TokenType::slash) {
        OpCode op;
        if (tok.tokenType == TokenType::star) {
            op = OpCode::mul;
        } else {
            op = OpCode::div;
        }
        Advance();
        auto binaryExpr = std::make_shared<BinaryExpr>();
        binaryExpr->op = op;
        binaryExpr->left = left;
        binaryExpr->right = ParseFactor();

        left = binaryExpr;
    }
    return left;
}

std::shared_ptr<AstNode> Parser::ParseFactor() {
    if (tok.tokenType == TokenType::l_parent) {
        Advance();
        auto expr = ParseExpr();
        assert (Expect(TokenType::r_parent));
        Advance();
        return expr;
    } else if (tok.tokenType == TokenType::identifier) {
        auto expr = std::make_shared<VariableAccessExpr>();
        expr->name = tok.content;
        Advance();
        return expr;
    }
    else {
        auto factor = std::make_shared<NumberExpr>();
        factor->number = tok.value;
        factor->ty = tok.ty;
        Advance();
        return factor;
    }
}


bool Parser::Expect(TokenType tokenType) {
    if (tok.tokenType == tokenType) {
        return true;
    }
    return false;
}

bool Parser::Consume(TokenType tokenType) {
    if (Expect(tokenType)) {
        Advance();
        return true;
    }
    return false;
}

void Parser::Advance() {
    lexer.NextToken(tok);
}