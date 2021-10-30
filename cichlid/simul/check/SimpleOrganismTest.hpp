#ifndef SimpleOrganismTest_HPP
#define SimpleOrganismTest_HPP

#include <iostream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>

using namespace std;
using namespace CppUnit;

class SimpleOrganismTest : public TestCase {

public:

    void test_constructor1(void);
    void test_getInstance1(void);
//     void test_getInstance(void);
    void test_copulate1(void);
    void test_copulate2(void);
     void test_meiosis(void);
//     void test_getGenotype(void);

    explicit SimpleOrganismTest(const string& name) : TestCase(name) {}
    SimpleOrganismTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;

        pSuite->addTest(new TestCaller<SimpleOrganismTest>
                         ("SimpleOrganismTest", &SimpleOrganismTest::test_constructor1));

        pSuite->addTest(new TestCaller<SimpleOrganismTest>
                         ("SimpleOrganismTest", &SimpleOrganismTest::test_getInstance1));

        pSuite->addTest(new TestCaller<SimpleOrganismTest>
                        ("SimpleOrganismTest", &SimpleOrganismTest::test_meiosis));
         
        pSuite->addTest(new TestCaller<SimpleOrganismTest>
                        ("SimpleOrganismTest", &SimpleOrganismTest::test_copulate1));

        pSuite->addTest(new TestCaller<SimpleOrganismTest>
                        ("SimpleOrganismTest", &SimpleOrganismTest::test_copulate2));

//         pSuite->addTest(new TestCaller<SimpleOrganismTest>
//                         ("SimpleOrganismTest", &SimpleOrganismTest::test_getGenotype));
        
        return pSuite;
    }

};




#endif
