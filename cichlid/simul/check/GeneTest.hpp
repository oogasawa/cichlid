#ifndef GeneTest_HPP
#define GeneTest_HPP

#include <iostream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>


using namespace std;
using namespace CppUnit;

class GeneTest : public TestCase {

public:

    void test_StableGene_constructor1();
    void test_StableGene_constructor2a();
    void test_StableGene_constructor2b();
  //    void test_StableGene_assign1();
    void test_StableGene_factory1();
    void test_StableGene_factory2a();
    void test_StableGene_factory2b();
    void test_StableGene_copy();

    void test_AlleleFreqs();

    explicit GeneTest(const string& name) : TestCase(name) {}
    GeneTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;


        pSuite->addTest(new TestCaller<GeneTest>
                        ("GeneTest", 
                         &GeneTest::test_StableGene_constructor1));
        pSuite->addTest(new TestCaller<GeneTest>
                        ("GeneTest", 
                         &GeneTest::test_StableGene_constructor2a));
        pSuite->addTest(new TestCaller<GeneTest>
                        ("GeneTest", 
                         &GeneTest::test_StableGene_constructor2b));
//          pSuite->addTest(new TestCaller<GeneTest>
//                         ("GeneTest", 
//                          &GeneTest::test_StableGene_assign1));
        pSuite->addTest(new TestCaller<GeneTest>
                        ("GeneTest", 
                         &GeneTest::test_StableGene_factory1));
        pSuite->addTest(new TestCaller<GeneTest>
                        ("GeneTest", 
                         &GeneTest::test_StableGene_factory2a));
        pSuite->addTest(new TestCaller<GeneTest>
                        ("GeneTest", 
                         &GeneTest::test_StableGene_factory2b));
        pSuite->addTest(new TestCaller<GeneTest>
                        ("GeneTest", 
                         &GeneTest::test_StableGene_copy));
	pSuite->addTest(new TestCaller<GeneTest>
			("GeneTest", 
			 &GeneTest::test_AlleleFreqs));

        return pSuite;
    }

};


#endif
