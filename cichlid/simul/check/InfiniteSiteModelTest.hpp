#ifndef InfiniteSiteModelTest_HPP
#define InfiniteSiteModelTest_HPP

#include <iostream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>


using namespace std;
using namespace CppUnit;

class InfiniteSiteModelTest : public TestCase {

public:

    void test_countMismatch0();
    void test_countMismatch1();
    void test_countMismatch2();
    void test_countMismatch3();
    void test_countMismatch4();
    void test_countMismatch5();
    void test_copy();
    void test_mutation();
    void test_recombination();

    explicit InfiniteSiteModelTest(const string& name) : TestCase(name) {}
    InfiniteSiteModelTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;

        pSuite->addTest(new TestCaller<InfiniteSiteModelTest>
                        ("InfiniteSiteModelTest", 
                         &InfiniteSiteModelTest::test_countMismatch0));

        pSuite->addTest(new TestCaller<InfiniteSiteModelTest>
                        ("InfiniteSiteModelTest", 
                         &InfiniteSiteModelTest::test_countMismatch1));

        pSuite->addTest(new TestCaller<InfiniteSiteModelTest>
                        ("InfiniteSiteModelTest", 
                         &InfiniteSiteModelTest::test_countMismatch2));

        pSuite->addTest(new TestCaller<InfiniteSiteModelTest>
                        ("InfiniteSiteModelTest", 
                         &InfiniteSiteModelTest::test_countMismatch3));

        pSuite->addTest(new TestCaller<InfiniteSiteModelTest>
                        ("InfiniteSiteModelTest", 
                         &InfiniteSiteModelTest::test_countMismatch4));

        pSuite->addTest(new TestCaller<InfiniteSiteModelTest>
                        ("InfiniteSiteModelTest", 
                         &InfiniteSiteModelTest::test_countMismatch5));

        pSuite->addTest(new TestCaller<InfiniteSiteModelTest>
                        ("InfiniteSiteModelTest", 
                         &InfiniteSiteModelTest::test_copy));

        pSuite->addTest(new TestCaller<InfiniteSiteModelTest>
                        ("InfiniteSiteModelTest", 
                         &InfiniteSiteModelTest::test_mutation));

        pSuite->addTest(new TestCaller<InfiniteSiteModelTest>
                        ("InfiniteSiteModelTest", 
                         &InfiniteSiteModelTest::test_recombination));

        return pSuite;
    }

};


#endif
