#ifndef IdentifiersTest_HPP
#define IdentifiersTest_HPP

#include <iostream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>


using namespace std;
using namespace CppUnit;

class IdentifiersTest : public TestCase {

public:

    void test_it();

    explicit IdentifiersTest(const string& name) : TestCase(name) {}
    IdentifiersTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;

        pSuite->addTest(new TestCaller<IdentifiersTest>("IdentifiersTest", &IdentifiersTest::test_it));

        return pSuite;
    }

};


#endif
