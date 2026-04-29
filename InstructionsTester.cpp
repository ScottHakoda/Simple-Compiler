#include "Instructions.h"

int main() {
    InstructionsClass code;

    code.PushValue(500); // 500 to stack
    code.PopAndStore(1); // to any slot number of mData
    code.PushVariable(1); // from mData back onto stack
    code.PopAndWrite();

    code.PushValue(100);
    code.PushValue(8);
    code.PopPopDivPush();
    code.PopAndWrite(); // should print 12

    code.PushValue(100);
    code.PushValue(8);
    code.PopPopMulPush();
    code.PopAndWrite(); // should print 800

    code.PushValue(100);
    code.PushValue(8);
    code.PopPopAddPush();
    code.PopAndWrite(); // should print 108

    code.PushValue(100);
    code.PushValue(8);
    code.PopPopSubPush();
    code.PopAndWrite(); // should print 92

    code.PushValue(5);
    code.PushValue(8);
    code.PopPopLessPush();
    code.PopAndWrite(); // should print 1

    code.PushValue(5);
    code.PushValue(4);
    code.PopPopGreaterPush();
    code.PopAndWrite(); // should print 1

    code.PushValue(5);
    code.PushValue(4);
    code.PopPopEqualPush();
    code.PopAndWrite(); // should print 0

    code.PushValue(5);
    code.PushValue(4);
    code.PopPopNotEqualPush();
    code.PopAndWrite(); // should print 1

    code.PushValue(0);
    code.PushValue(0);
    code.PopPopAndPush();
    code.PopAndWrite(); // should print 0
    code.PushValue(0);
    code.PushValue(1);
    code.PopPopOrPush();
    code.PopAndWrite(); // should print 1

    code.PushValue(0);
    code.PushValue(1);
    code.PopPopLessPush();
    unsigned char * addressToSkipIfZero0 = code.SkipIfZeroStack();
    code.PushValue(123);
    code.PopAndWrite(); // should print 123
    code.SetOffset(addressToSkipIfZero0, code.GetAddress() - addressToSkipIfZero0 - 4);

    code.PushValue(2);
    code.PushValue(1);
    code.PopPopLessPush();
    unsigned char * addressToSkipIfZero1 = code.SkipIfZeroStack();
    code.PushValue(321);
    code.PopAndWrite(); // shouldn't print 123
    code.SetOffset(addressToSkipIfZero1, code.GetAddress() - addressToSkipIfZero1 - 4);

    unsigned char * loopStart = code.GetAddress();
    code.PushValue(0);
    code.PushValue(5);
    code.PopPopLessPush();
    unsigned char * addressToJumpIfZero2 = code.SkipIfZeroStack();
    code.PushValue(321);
    code.PopAndWrite();
    unsigned char * jumpBackToLoopStart = code.Jump();
    code.SetOffset(jumpBackToLoopStart, loopStart - (jumpBackToLoopStart + 4));
    code.SetOffset(addressToJumpIfZero2, code.GetAddress() - addressToJumpIfZero2 - 4);


    code.Finish();
    code.Execute();
    return 0;
}
