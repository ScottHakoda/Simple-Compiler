const int MAX_INSTRUCTIONS = 5000;
const int MAX_DATA = 5000;

class InstructionsClass
{
public:
    InstructionsClass();
    void Finish();
    void Execute();
    void PushValue(int value);

    void WriteSpaceLinux64();
    void WriteEndlLinux64();
    void PopAndWrite();
    unsigned char * GetAddress();

    void PushVariable(int index);
    void PopAndStore(int index);
    void PopPopDivPush();
    void PopPopMulPush();
    void PopPopAddPush();
    void PopPopSubPush();

    void PopPopLessPush();
    void PopPopLessEqualPush();
    void PopPopGreaterPush();
    void PopPopGreaterEqualPush();
    void PopPopEqualPush();
    void PopPopNotEqualPush();

    void PopPopAndPush();
    void PopPopOrPush();

    unsigned char * SkipIfZeroStack();
    unsigned char * Jump();
    void SetOffset(unsigned char *codeAddress, int offset);
    

    void PrintAllMachineCodes();

private:
    void Encode(unsigned char c);
    void Encode(int x);
    void Encode(long long x);
    void Encode(void * p);
    int * GetMem(int index);
    void PrintIntegerLinux64();
    void WriteMinusLinux64();
    void Call(void * function_address);
    void PopPopComparePush(unsigned char relational_operator);


    unsigned char mCode[MAX_INSTRUCTIONS];
    int mCurrent; // where we are in mCode
    int mPrintInteger;
        // Location to store an integer about to be printed.
    int mTempInteger;
        // Location to store one char of integer to be printed.

    int mStartOfPrint;
        // The value of mCurrent where PrintIntegerLinux 64 starts.
        // Jump to this offset of mCode to print.
    int mStartOfMain;
        // the value of mCurrent after coding the Print functions.
        // Jump to this offset of mCode to start program execution.
    char mMinusString; // Holds '-'
    char mSpaceString; // Holds ' '
    char mEndlString; // Holds '\n'
    int mData[MAX_DATA];
};