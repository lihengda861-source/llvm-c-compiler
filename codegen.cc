#include "codegen.h"
#include "llvm/IR/Verifier.h"

using namespace llvm;

// 在ir层面已经常量折叠了
// 编译的是release debug版本的
// define i32 @main() {
// entry:
//   %0 = call i32 (i8, ...) @printf(ptr @0, i32 4)
//   %1 = call i32 (i8, ...) @printf(ptr @1, i32 10)
// }

llvm::Value *  CodeGen::VisitProgram(Program *p) {
    //printf
    auto printfFuncType = FunctionType::get(irBuilder.getInt32Ty(), {irBuilder.getInt8Ty()}, true);
    auto printfFunc = Function::Create(printfFuncType, GlobalValue::ExternalLinkage, "printf", module.get());

    auto mFuncType =  FunctionType::get(irBuilder.getInt32Ty(), false);
    auto mFunc = Function::Create(mFuncType, GlobalValue::ExternalLinkage, "main", module.get());

    BasicBlock *entryBB = BasicBlock::Create(context, "entry", mFunc);

    irBuilder.SetInsertPoint(entryBB);

    for (auto &expr : p->exprVec) {
        llvm::Value *p = expr->Accept(this);
        irBuilder.CreateCall(printfFunc, {irBuilder.CreateGlobalStringPtr("expr val: %d\n"), p});
    }

    llvm::Value *ret = irBuilder.CreateRet(irBuilder.getInt32(0));

    verifyFunction(*mFunc);

    module->print(llvm::outs(), nullptr);
    return nullptr;
}

llvm::Value *  CodeGen::VisitBinaryExpr(BinaryExpr *binaryExpr) {
    llvm::Value *left = binaryExpr->left->Accept(this);
    llvm::Value *right =  binaryExpr->right->Accept(this);

    switch (binaryExpr->op)
    {   
    case OpCode::add: {
        return irBuilder.CreateNSWAdd(left, right);
    }
    case OpCode::sub: {
        return irBuilder.CreateNSWSub(left, right);
    }
    case OpCode::mul: {
        return irBuilder.CreateNSWMul(left, right);
    }
    case OpCode::div: {
        return irBuilder.CreateSDiv(left, right);
    }
    default:
        return nullptr;
    }
}

llvm::Value *  CodeGen::VisitNumberExpr(NumberExpr * numberExpr) {
    return irBuilder.getInt32(numberExpr->number);
}

llvm::Value *  CodeGen::VisitVariableDecl(VariableDecl *decl) {
    return nullptr;
}

llvm::Value *  CodeGen::VisitAssignExpr(AssignExpr *expr) {
    return nullptr;
}

llvm::Value *  CodeGen::VisitVariableAccessExpr(VariableAccessExpr * factorExpr) {
    return nullptr;
}