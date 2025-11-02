#pragma once
#include "printVistor.h"




PrintVistor::PrintVistor(std::shared_ptr<Program> program) {
    VisitProgram(program.get());
}

llvm::Value *  PrintVistor::VisitVariableDecl(VariableDecl *decl) {
    if (decl->ty == CType::GetIntTy()) {
        llvm::outs() << "int " << decl->name << ";";
    }
    return nullptr;
}

llvm::Value *  PrintVistor::VisitAssignExpr(AssignExpr *expr) {
    expr->left->Accept(this);
    llvm::outs() << "=" ;
    expr->right->Accept(this);
    return nullptr;
}

llvm::Value *  PrintVistor::VisitVariableAccessExpr(VariableAccessExpr * variableAccessExpr) {
    llvm::outs() << variableAccessExpr->name;
    return nullptr;
}

llvm::Value *  PrintVistor::VisitProgram(Program *p)  {
    for (auto &expr : p->exprVec) {
        expr->Accept(this);
        llvm::outs() << "\n";
    }
    return nullptr;
}

llvm::Value *  PrintVistor::VisitBinaryExpr(BinaryExpr *binaryExpr) {
    binaryExpr->left->Accept(this);
    switch (binaryExpr->op)
    {   
    case OpCode::add: {
        llvm::outs() << "+";
        break;
    }
    case OpCode::sub: {
        llvm::outs() << "-";
        break;
    }
    case OpCode::mul: {
        llvm::outs() << "*";
        break;
    }
    case OpCode::div: {
        llvm::outs() << "/";
        break;
    }
    default:
        break;
    }
    binaryExpr->right->Accept(this);
    return nullptr;
}

llvm::Value *  PrintVistor::VisitNumberExpr(NumberExpr * numberExpr)  {
    llvm::outs() << numberExpr->number;
    return nullptr;
}