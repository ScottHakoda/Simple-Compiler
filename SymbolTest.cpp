//#include <windows.h>
//#include <iostream>
//#include <string>
//
//#include "Symbol.h"
//
//// Simple test helpers
//static int failures = 0;
//static void ExpectEq(const char* where, int expected, int actual) {
//    if (expected != actual) {
//        std::cout << "FAIL: " << where << " - expected " << expected << " got " << actual << "\n";
//        ++failures;
//    }
//}
//static void ExpectEqU(const char* where, unsigned expected, unsigned actual) {
//    if (expected != actual) {
//        std::cout << "FAIL: " << where << " - expected " << expected << " got " << actual << "\n";
//        ++failures;
//    }
//}
//static void ExpectTrue(const char* where, bool v) {
//    if (!v) {
//        std::cout << "FAIL: " << where << " - expected true\n";
//        ++failures;
//    }
//}
//static void ExpectFalse(const char* where, bool v) {
//    if (v) {
//        std::cout << "FAIL: " << where << " - expected false\n";
//        ++failures;
//    }
//}
//
//// Non-fatal tests (run in-process)
//void Test_AddAndLookup() {
//    SymbolTableClass sym;
//    ExpectEqU("GetCount initially", 0u, sym.GetCount());
//
//    sym.AddEntry("x");
//    ExpectTrue("Exists x", sym.Exists("x"));
//    ExpectEq("GetIndex x", 0, sym.GetIndex("x"));
//    ExpectEqU("GetCount after x", 1u, sym.GetCount());
//
//    sym.SetValue("x", 42);
//    ExpectEq("GetValue x", 42, sym.GetValue("x"));
//
//    sym.AddEntry("y");
//    ExpectTrue("Exists y", sym.Exists("y"));
//    ExpectEq("GetIndex y", 1, sym.GetIndex("y"));
//    ExpectEqU("GetCount after y", 2u, sym.GetCount());
//
//    sym.SetValue("y", -5);
//    ExpectEq("GetValue y", -5, sym.GetValue("y"));
//}
//
//void Test_MissingIndex() {
//    SymbolTableClass sym;
//    ExpectEq("GetIndex missing", -1, sym.GetIndex("nope"));
//    ExpectFalse("Exists missing", sym.Exists("nope"));
//}
//
//// Child process entrypoints for death tests.
//// When run with --run-fatal <name> the process executes the fatal call.
//// If the fatal call actually causes the process to terminate abnormally
//// (exit/non-zero), the parent treats that as a passed death-test.
//int RunFatalByName(const std::string& name) {
//    if (name == "AddDuplicate") {
//        SymbolTableClass sym;
//        sym.AddEntry("dup");
//        // This second call is expected (by original tests) to terminate the process.
//        sym.AddEntry("dup");
//        return 0; // If we get here, the function didn't die.
//    }
//    else if (name == "GetValueMissing") {
//        SymbolTableClass sym;
//        (void)sym.GetValue("missing_var");
//        return 0;
//    }
//    else if (name == "SetValueMissing") {
//        SymbolTableClass sym;
//        sym.SetValue("missing_var", 1);
//        return 0;
//    }
//    std::cerr << "Unknown fatal test: " << name << "\n";
//    return 2;
//}
//
//// Parent helper to spawn a child run of this executable and check exit code != 0
//bool RunChildExpectDeath(const char* exePath, const std::string& testName, DWORD timeoutMs = 5000) {
//    // Construct command line: "<exePath>" --run-fatal <testName>
//    std::string cmd = "\"";
//    cmd += exePath;
//    cmd += "\" --run-fatal ";
//    cmd += testName;
//
//    // CreateProcess modifies the command line buffer, so create a writable copy.
//    std::vector<char> cmdBuf(cmd.begin(), cmd.end());
//    cmdBuf.push_back('\0');
//
//    STARTUPINFOA si = {};
//    si.cb = sizeof(si);
//    PROCESS_INFORMATION pi = {};
//
//    BOOL ok = CreateProcessA(
//        NULL,              // lpApplicationName
//        cmdBuf.data(),     // lpCommandLine
//        NULL, NULL, FALSE, // proc/thread attrs, inherit handles
//        0, NULL,           // creation flags, environment
//        NULL,              // current directory
//        &si, &pi);
//
//    if (!ok) {
//        std::cerr << "CreateProcess failed for child: " << GetLastError() << "\n";
//        return false;
//    }
//
//    DWORD wait = WaitForSingleObject(pi.hProcess, timeoutMs);
//    if (wait == WAIT_TIMEOUT) {
//        TerminateProcess(pi.hProcess, 0xDEAD);
//        CloseHandle(pi.hProcess);
//        CloseHandle(pi.hThread);
//        std::cerr << "Child timed out\n";
//        return false;
//    }
//
//    DWORD exitCode = 0;
//    if (!GetExitCodeProcess(pi.hProcess, &exitCode)) {
//        std::cerr << "GetExitCodeProcess failed\n";
//        CloseHandle(pi.hProcess);
//        CloseHandle(pi.hThread);
//        return false;
//    }
//
//    CloseHandle(pi.hProcess);
//    CloseHandle(pi.hThread);
//
//    // Death test passes if child exited with non-zero (abnormal) code.
//    if (exitCode != 0) {
//        std::cout << "Death test '" << testName << "' passed (child exit " << exitCode << ")\n";
//        return true;
//    }
//    else {
//        std::cout << "Death test '" << testName << "' failed (child exit 0)\n";
//        return false;
//    }
//}
//
////int main(int argc, char** argv) {
////    // If invoked as child for a fatal test, execute that and return.
////    if (argc >= 3 && std::string(argv[1]) == "--run-fatal") {
////        return RunFatalByName(argv[2]);
////    }
////
////    // Run non-fatal tests
////    Test_AddAndLookup();
////    Test_MissingIndex();
////
////    // Run death tests by spawning child processes
////    char exePath[MAX_PATH] = { 0 };
////    if (GetModuleFileNameA(NULL, exePath, MAX_PATH) == 0) {
////        std::cerr << "GetModuleFileName failed\n";
////        return 1;
////    }
////
////    // For each death test, expect the child process to exit with non-zero.
////    if (!RunChildExpectDeath(exePath, "AddDuplicate")) ++failures;
////    if (!RunChildExpectDeath(exePath, "GetValueMissing")) ++failures;
////    if (!RunChildExpectDeath(exePath, "SetValueMissing")) ++failures;
////
////    if (failures == 0) {
////        std::cout << "ALL TESTS PASSED\n";
////    }
////    else {
////        std::cout << failures << " TEST(S) FAILED\n";
////    }
////
////    // Return number of failures as exit code.
////    return failures;
////}