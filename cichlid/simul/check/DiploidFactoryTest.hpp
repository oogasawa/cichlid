#ifndef DiploidFactoryTest_HPP
#define DiploidFactoryTest_HPP

#include <iostream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>


using namespace std;
using namespace CppUnit;

class DiploidFactoryTest : public TestCase {

public:

    void test_it(void);

    explicit DiploidFactoryTest(const string& name) : TestCase(name) {}
    DiploidFactoryTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;

        pSuite->addTest(new TestCaller<DiploidFactoryTest>
                        ("DiploidFactoryTest", &DiploidFactoryTest::test_it));

        return pSuite;
    }

};


#endif
