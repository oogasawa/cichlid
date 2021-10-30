#ifndef TEST_STATISTICS_HPP
#define TEST_STATISTICS_HPP

#include <iostream>
#include <vector>
#include <cichlid/cichlid_utils.hpp>
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>

using namespace std;
using namespace CppUnit;
using namespace UTILS;

class StatisticsTest : public TestCase {
    UTILS::distribution* T;
    UTILS::distribution* chi;
public:
    void setUp() {
        T   = new UTILS::Student;
        chi = new UTILS::chisq;
    }

    void tearDown() {
        delete T;
        delete chi;
    }

    void test_set_interval1();
    void test_set_interval2();
    //    void test_set_interval3();
    //    void test_set_interval4();

    void test_chisq();
    void test_Student();

    explicit StatisticsTest(const string& name) : TestCase(name) {}
    StatisticsTest(void) {}

    static Test *suite() {
        TestSuite* suite = new TestSuite;

        suite->addTest(new TestCaller<StatisticsTest>("StatisticsTest", &StatisticsTest::test_set_interval1));
        suite->addTest(new TestCaller<StatisticsTest>("StatisticsTest", &StatisticsTest::test_set_interval2));
        //        suite->addTest(new TestCaller<StatisticsTest>("StatisticsTest", test_set_interval3));
        //        suite->addTest(new TestCaller<StatisticsTest>("StatisticsTest", test_set_interval4));
        suite->addTest(new TestCaller<StatisticsTest>("StatisticsTest", &StatisticsTest::test_chisq));
        suite->addTest(new TestCaller<StatisticsTest>("StatisticsTest", &StatisticsTest::test_Student));
        return suite;
    }

};


#endif
