#ifndef PedigreeTest_HPP
#define PedigreeTest_HPP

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

class PedigreeTest : public TestCase {

public:

    void test_factory1a();
    void test_factory1b();
//     test_factory1();
//     test_factory2();
    void test_factorySPa();
    void test_factorySPb();

    explicit PedigreeTest(const string& name) : TestCase(name) {}
    PedigreeTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;

        pSuite->addTest(new TestCaller<PedigreeTest>
                        ("PedigreeTest", 
                         &PedigreeTest::test_factory1a));

        pSuite->addTest(new TestCaller<PedigreeTest>
                        ("PedigreeTest", 
                         &PedigreeTest::test_factory1b));

        pSuite->addTest(new TestCaller<PedigreeTest>
                        ("PedigreeTest", 
                         &PedigreeTest::test_factorySPa));

//         pSuite->addTest(new TestCaller<PedigreeTest>
//                         ("PedigreeTest", 
//                          &PedigreeTest::test_factorySPb));

        return pSuite;
    }

};


#endif
