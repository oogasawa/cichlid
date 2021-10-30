#ifndef TEST_NUMERICAL_HPP
#define TEST_NUMERICAL_HPP

#include <string>
#include <vector>
#include <cichlid/cichlid_utils.hpp>
#include <cppunit/TestCase.h>
#include <cppunit/TestSuite.h>
#include <cppunit/TestCaller.h>

using namespace std;
using namespace CppUnit;

class NumericalTest : public TestCase 
{

public:
    NumericalTest(void) {}

    void test_Student_cdf();
    void test_Student_cdf2();
    void test_chisq_cdf();
    //    void test_normal_cdf();

    NumericalTest(const string& name) : TestCase(name) {}
    
    static Test *suite() {
        TestSuite* suite = new TestSuite("NumericalTest");

        suite->addTest(new TestCaller<NumericalTest>("NumericalTest", &NumericalTest::test_Student_cdf));
        suite->addTest(new TestCaller<NumericalTest>("NumericalTest", &NumericalTest::test_Student_cdf2));
        suite->addTest(new TestCaller<NumericalTest>("NumericalTest", &NumericalTest::test_chisq_cdf));

        return suite;
    }

};


#endif 
