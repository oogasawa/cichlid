
#include "UtilsTest.hpp"
#include <vector>


void
UtilsTest::
test_BinaryVector(void)
{
    vector<bool> res1 = UTILS::toBinaryVector((unsigned int)3);
    vector<bool> ans(2);
    ans[0] = true;
    ans[1] = true;
    try {
        CPPUNIT_ASSERT(res1 == ans);
    }
    catch (...) {
        UTILS::PRINT_DEBUG=true;
        UTILS::PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("result", UTILS::toString(res1));
        dbg.print();
        UTILS::PRINT_DEBUG=false;
        throw; // re-throw the exception.
    }

    res1 = UTILS::toBinaryVector((unsigned int)6);
    ans.resize(3);
    ans[0] = false;
    ans[1] = true;
    ans[2] = true;
    try {
        CPPUNIT_ASSERT(res1 == ans);
    }
    catch (...) {
        UTILS::PRINT_DEBUG=true;
        UTILS::PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("result", UTILS::toString(res1));
        dbg.print();
        UTILS::PRINT_DEBUG=false;
        throw; // re-throw the exception.
    }

}

/* 空のvectorを変換する。空文字列に変換される。*/
void
UtilsTest::
test_toString_vec(void)
{
    vector<int> dummy;
    CPPUNIT_ASSERT(UTILS::toString(dummy) == "");
}
