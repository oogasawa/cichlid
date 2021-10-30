#ifndef TEST_CICHLID_UTILS_HPP
#define TEST_CICHLID_UTILS_HPP

#include <string>
#include <vector>
#include <cichlid/cichlid_utils.hpp>
#include <cppunit/TestCase.h>
#include <cppunit/TestSuite.h>
#include <cppunit/TestCaller.h>

using namespace std;
using namespace CppUnit;
using namespace UTILS;

class UtilsTest : public TestCase 
{

public:
    UtilsTest(void) {}

    void test_BinaryVector();
    void test_toString_vec();

    UtilsTest(const string& name) : TestCase(name) {}
    
    static Test *suite() {
        TestSuite* suite = new TestSuite("UtilsTest");

        suite->addTest(new TestCaller<UtilsTest>
                       ("UtilsTest", &UtilsTest::test_BinaryVector));
        suite->addTest(new TestCaller<UtilsTest>
                       ("UtilsTest", &UtilsTest::test_toString_vec));

        return suite;
    }

};


#endif 
