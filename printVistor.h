#pragma once
#include "ast.h"
#include "parser.h"

class PrintVistor : public Vistor {
public: 
    PrintVistor(std::shared_ptr<Program> program);

    llvm::Value *  VisitProgram(Program *p) override;
    llvm::Value *  VisitVariableDecl(VariableDecl *decl) override;
    llvm::Value *  VisitBinaryExpr(BinaryExpr *binaryExpr) override;
    llvm::Value *  VisitAssignExpr(AssignExpr *expr) override;
    llvm::Value *  VisitNumberExpr(NumberExpr * factorExpr) override;
    llvm::Value *  VisitVariableAccessExpr(VariableAccessExpr * factorExpr) override;
};
