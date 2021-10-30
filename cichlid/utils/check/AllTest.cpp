
#define UNIT_TEST

#include <cichlid/cichlid.hpp>
#include <cppunit/TextTestRunner.h>
//#include "Array2DTest.hpp"
#include "NumericalTest.hpp"
#include "RandomTest.hpp"
#include "StatisticsTest.hpp"
#include "UtilsTest.hpp"


using namespace CppUnit;

int main(int argc, char* argv[])
{

    try {

        UTILS::set_seed((unsigned long int)3);

        CppUnit::TextTestRunner runner;
        
        //        runner.addTest(Array2DTest::suite());

        runner.addTest(NumericalTest::suite());
        runner.addTest(RandomTest::suite());
        runner.addTest(StatisticsTest::suite());
        runner.addTest(UtilsTest::suite());
        
        runner.run("", false);
    }
    catch (UTILS::RecoverableException& err) {
        cerr << err.report(__FILE__, __LINE__, "main") << endl;
    }
    catch (...) {
        cerr << "Unexpected Exception." << endl;
    }
    return 0;
}
