#ifndef InfiniteAlleleGeneTest_HPP
#define InfiniteAlleleGeneTest_HPP

#include <iostream>
#include <vector>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>


using namespace std;
using namespace CppUnit;

class InfiniteAlleleGeneTest : public TestCase {

public:

    void test_getNewIndex();
    void test_getNewIndex2();

    void test_InfiniteAlleleGene_factory1();
    void test_InfiniteAlleleGene_factory2a();
    void test_InfiniteAlleleGene_factory2b();
    //    void test_InfiniteAlleleGene_copy();

    void test_AlleleFreqs();
    void test_Mutation();

    explicit InfiniteAlleleGeneTest(const string& name) : TestCase(name) {}
    InfiniteAlleleGeneTest(void) {}

    static Test* suite() {
        TestSuite* pSuite = new TestSuite;


        pSuite->addTest(new TestCaller<InfiniteAlleleGeneTest>
                        ("InfiniteAlleleGeneTest", 
                         &InfiniteAlleleGeneTest::test_getNewIndex));
        pSuite->addTest(new TestCaller<InfiniteAlleleGeneTest>
                        ("InfiniteAlleleGeneTest", 
                         &InfiniteAlleleGeneTest::test_getNewIndex2));


//          pSuite->addTest(new TestCaller<InfiniteAlleleGeneTest>
//                         ("InfiniteAlleleGeneTest", 
//                          &InfiniteAlleleGeneTest::test_InfiniteAlleleGene_assign1));
        pSuite->addTest(new TestCaller<InfiniteAlleleGeneTest>
                        ("InfiniteAlleleGeneTest", 
                         &InfiniteAlleleGeneTest::test_InfiniteAlleleGene_factory1));
        pSuite->addTest(new TestCaller<InfiniteAlleleGeneTest>
                        ("InfiniteAlleleGeneTest", 
                         &InfiniteAlleleGeneTest::test_InfiniteAlleleGene_factory2a));
        pSuite->addTest(new TestCaller<InfiniteAlleleGeneTest>
                        ("InfiniteAlleleGeneTest", 
                         &InfiniteAlleleGeneTest::test_InfiniteAlleleGene_factory2b));
//         pSuite->addTest(new TestCaller<InfiniteAlleleGeneTest>
//                         ("InfiniteAlleleGeneTest", 
//                          &InfiniteAlleleGeneTest::test_InfiniteAlleleGene_copy));
	pSuite->addTest(new TestCaller<InfiniteAlleleGeneTest>
			("InfiniteAlleleGeneTest", 
			 &InfiniteAlleleGeneTest::test_AlleleFreqs));
	pSuite->addTest(new TestCaller<InfiniteAlleleGeneTest>
			("InfiniteAlleleGeneTest", 
			 &InfiniteAlleleGeneTest::test_Mutation));

        return pSuite;
    }

};


#endif
