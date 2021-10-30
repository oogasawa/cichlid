#ifndef ChromosomeTest_HPP
#define ChromosomeTest_HPP

#include <iostream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>


using namespace std;
using namespace CppUnit;

class ChromosomeTest : public TestCase {

public:

    void test_GeneID();
    void test_constructor();
    void test_recombination();

    explicit ChromosomeTest(const string& name) : TestCase(name) {}
    ChromosomeTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;

        pSuite->addTest(new TestCaller<ChromosomeTest>("ChromosomeTest", &ChromosomeTest::test_GeneID));
        pSuite->addTest(new TestCaller<ChromosomeTest>("ChromosomeTest", &ChromosomeTest::test_constructor));
        pSuite->addTest(new TestCaller<ChromosomeTest>("ChromosomeTest", &ChromosomeTest::test_recombination));
        return pSuite;
    }

};


#endif
