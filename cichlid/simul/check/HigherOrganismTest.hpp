#ifndef HigherOrganismTest_HPP
#define HigherOrganismTest_HPP

#include <iostream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>

using namespace std;
using namespace CppUnit;

class HigherOrganismTest : public TestCase {

public:

    void test_constructor(void);
    void test_getInstance(void);
    void test_copulate(void);
    void test_copulate2(void);
    void test_meiosis(void);
    void test_getGenotype(void);
    //    void test_recast(void);

    explicit HigherOrganismTest(const string& name) : TestCase(name) {}
    HigherOrganismTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;

        pSuite->addTest(new TestCaller<HigherOrganismTest>
                         ("HigherOrganismTest", &HigherOrganismTest::test_constructor));

        pSuite->addTest(new TestCaller<HigherOrganismTest>
                         ("HigherOrganismTest", &HigherOrganismTest::test_meiosis));

        pSuite->addTest(new TestCaller<HigherOrganismTest>
                        ("HigherOrganismTest", &HigherOrganismTest::test_getInstance));

        pSuite->addTest(new TestCaller<HigherOrganismTest>
                        ("HigherOrganismTest", &HigherOrganismTest::test_copulate));

        pSuite->addTest(new TestCaller<HigherOrganismTest>
                        ("HigherOrganismTest", &HigherOrganismTest::test_copulate2));

        pSuite->addTest(new TestCaller<HigherOrganismTest>
                        ("HigherOrganismTest", &HigherOrganismTest::test_getGenotype));
        
        return pSuite;
    }

};




#endif
