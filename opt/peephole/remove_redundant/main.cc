#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IRReader/IRReader.h"
#include "llvm/Bitcode/BitcodeWriter.h"
#include "llvm/Support/SourceMgr.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/raw_ostream.h"
#include <memory>
#include <map>
#include <tuple>

using namespace llvm;

void removeRedundantLoads(Function &F) {
    for (BasicBlock &BB : F) {
        std::map<Value*, Instruction*> first_loads;
        
        std::vector<Instruction*> loadsToRemove;

        for (Instruction &inst : BB) {
            if (LoadInst *currentLoad = dyn_cast<LoadInst>(&inst)) {
                Value *reg = currentLoad->getPointerOperand();
                
                if (first_loads.count(reg)) {
                    Instruction *firstLoad = first_loads[reg];
                    currentLoad->replaceAllUsesWith(firstLoad);
                    loadsToRemove.push_back(currentLoad);
                } else {
                    first_loads[reg] = currentLoad;
                }
            }
        }

        for (Instruction *inst : loadsToRemove) {
            inst->eraseFromParent();
        }
    }
}

void removeRedundantBinaryOps(Function &F) {
    for (BasicBlock &BB : F) {
        std::map<std::tuple<Value*, Value*>, Instruction*> first_adds;
        
        std::vector<Instruction*> addsToRemove;

        for (Instruction &inst : BB) {
            if (inst.getOpcode() == Instruction::Add) {
                Value *op1 = inst.getOperand(0);
                Value *op2 = inst.getOperand(1);

                std::tuple<Value*, Value*> key = std::make_tuple(op1, op2);
                
                if (first_adds.count(key)) {
                    Instruction *firstAdd = first_adds[key];
                    inst.replaceAllUsesWith(firstAdd);
                    addsToRemove.push_back(&inst);
                } else {
                    first_adds[key] = &inst;
                }
            }
        }

        for (Instruction *inst : addsToRemove) {
            inst->eraseFromParent();
        }
    }
}


int main(int argc, char** argv) {

    if (argc < 3) {
        llvm::errs() << "Usage: " << argv[0] << " <input IR file> <output IR file>\n";
        return 1;
    }

    LLVMContext Context;
    SMDiagnostic Err;

    // Read the input bitcode
    std::unique_ptr<Module> M = parseIRFile(argv[1], Err, Context);
    if (!M) {
        Err.print(argv[0], errs());
        return 1;
    }
    errs() << "\n******************* Original IR ******************* \n";
    M->print(errs(), nullptr);
    errs() << "*************************************************** \n";

    // Iterate through all functions in the module and apply the optimizations
    for (llvm::Function &F : *M) {
        if (!F.isDeclaration()) {
            removeRedundantLoads(F);
            removeRedundantBinaryOps(F);
        }
    }

    errs() << "\n********************* New IR ********************** \n";
    M->print(errs(), nullptr);
    errs() << "*************************************************** \n";

    // Write the (unmodified) module to the output bitcode file
    std::error_code EC;
    raw_fd_ostream OS(argv[2], EC);
    if (EC) {
        errs() << "Error opening file " << argv[2] << ": " << EC.message() << "\n";
        return 1;
    }
    WriteBitcodeToFile(*M, OS);

    return 0;
}

