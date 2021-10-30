#ifndef PhenotypeTest_HPP
#define PhenotypeTest_HPP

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

class PhenotypeTest : public TestCase {

public:

    void test_construct0();
//     void test_construct1();
//     void test_asXML();

    explicit PhenotypeTest(const string& name) : TestCase(name) {}
    PhenotypeTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;

        pSuite->addTest(new TestCaller<PhenotypeTest>
                        ("PhenotypeTest", 
                         &PhenotypeTest::test_construct0));

        /*
          pSuite->addTest(new TestCaller<PhenotypeTest>
                        ("PhenotypeTest", 
                         &PhenotypeTest::test_construct1));

        pSuite->addTest(new TestCaller<PhenotypeTest>
                        ("PhenotypeTest", 
                         &PhenotypeTest::test_asXML));
        */
        return pSuite;
    }

};


#endif
