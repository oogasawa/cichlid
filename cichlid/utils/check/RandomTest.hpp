#ifndef CICHLID_TEST_randomTest_HPP
#define CICHLID_TEST_randomTest_HPP

#define TEST_WITH_xUNIT

#include <iostream>
#include <vector>
#include <cichlid/cichlid_utils.hpp>
#include <cppunit/TestSuite.h>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>

using namespace std;
using namespace CppUnit;

class RandomTest : public TestCase {
public:

  void testChoose0();
    void testPoisson05();
    void testPoisson10();
    //    void testFlat();
    void testBernoulli();
    //    void test_chisq();

    void testRandN();
    void testRandN2();
    void testPickUp();
  //    void testNRSampling1();
  //    void testNRSampling2();

    explicit RandomTest(const string& name) : TestCase(name) {}
    RandomTest(void) {}
    
    static Test *suite() {
        TestSuite* suite = new TestSuite("RandomTest");

        suite->addTest(new TestCaller<RandomTest>("RandomTest", 
                                                  &RandomTest::testChoose0));

        suite->addTest(new TestCaller<RandomTest>("RandomTest", 
                                                  &RandomTest::testPoisson10));

        suite->addTest(new TestCaller<RandomTest>("RandomTest", 
                                                  &RandomTest::testPoisson05));
        //        suite->addTest(new TestCaller<RandomTest>("RandomTest", RandomTest::testFlat));
        suite->addTest(new TestCaller<RandomTest>("RandomTest", 
                                                  &RandomTest::testBernoulli));
        suite->addTest(new TestCaller<RandomTest>("RandomTest", 
                                                  &RandomTest::testPickUp));
//          suite->addTest(new TestCaller
//                         <RandomTest>("RandomTest", 
//                                      &RandomTest::testNRSampling1));
//          suite->addTest(new TestCaller
//                         <RandomTest>("RandomTest", 
//                                      &RandomTest::testNRSampling2));
        suite->addTest(new TestCaller
                       <RandomTest>("RandomTest", 
                                    &RandomTest::testRandN));
        suite->addTest(new TestCaller
                       <RandomTest>("RandomTest", 
                                    &RandomTest::testRandN2));

        return suite;
    }

};


#endif
