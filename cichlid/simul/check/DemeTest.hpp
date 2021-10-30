#ifndef DemeTest_HPP
#define DemeTest_HPP

#include <iostream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>
#include <cichlid/cichlid.hpp>

using namespace std;
using namespace CppUnit;

double 
heterozygosity(const Deme* pDeme);

class DemeTest : public TestCase {

public:

    void test_ConstGeneDeme1();
    void test_ConstGeneDeme2();
    void test_ConstGeneDeme3();
    void test_emigrate0();
    void test_emigrate1a();
    void test_emigrate1b();
    void test_emigrate2a();
    void test_emigrate2b();
    void test_immigrate0();
    void test_immigrate1a();
    void test_immigrate2();
    void test_getInstance0();

    explicit DemeTest(const string& name) : TestCase(name) {}
    DemeTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;

        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_ConstGeneDeme1));

        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_ConstGeneDeme2));

        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_ConstGeneDeme3));


        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_emigrate0));

        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_emigrate1a));

        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_emigrate1b));

        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_emigrate2a));

        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_emigrate2b));

        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_immigrate0));

        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_immigrate1a));

        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_immigrate2));

        pSuite->addTest(new TestCaller<DemeTest>
                        ("DemeTest", 
                         &DemeTest::test_getInstance0));

        return pSuite;
    }

};


#endif
