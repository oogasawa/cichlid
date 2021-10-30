#ifndef PopulationTest_HPP
#define PopulationTest_HPP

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

class PopulationTest : public TestCase {

public:

    void test_migration1();
    void test_breed1();

    explicit PopulationTest(const string& name) : TestCase(name) {}
    PopulationTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;

        pSuite->addTest(new TestCaller<PopulationTest>
                        ("PopulationTest", 
                         &PopulationTest::test_migration1));

        pSuite->addTest(new TestCaller<PopulationTest>
                        ("PopulationTest", 
                         &PopulationTest::test_breed1));

        return pSuite;
    }

};


#endif
