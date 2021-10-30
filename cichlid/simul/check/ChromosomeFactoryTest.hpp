#ifndef ChromosomeFactoryTest_HPP
#define ChromosomeFactoryTest_HPP

#include <iostream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>


using namespace std;
using namespace CppUnit;


class ChromosomeFactoryTest : public TestCase {

public:

    void test_addLocusPos();

    explicit ChromosomeFactoryTest(const string& name) : TestCase(name) {}
    ChromosomeFactoryTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;

        pSuite->addTest(new TestCaller<ChromosomeFactoryTest>
                        ("ChromosomeFactoryTest", 
                         &ChromosomeFactoryTest::test_addLocusPos));

        return pSuite;
    }

};


#endif
