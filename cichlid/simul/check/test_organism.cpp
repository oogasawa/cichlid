
#define UNIT_TEST

#include <cichlid/cichlid.hpp>
#include <cppunit/TextTestRunner.h>
#include "SimpleOrganismTest.hpp"


using namespace CppUnit;

int main(int argc, char* argv[])
{

    try {

        UTILS::set_seed((unsigned long int)3);

        CppUnit::TextTestRunner runner;
        runner.addTest(SimpleOrganismTest::suite());
        
        runner.run("", false);
    }
    catch (UTILS::RecoverableException& err) {
        cerr << err.report(__FILE__, __LINE__, "main") << endl;
        exit(1);
    }
    catch (...) {
        cerr << "Unexpected Exception." << endl;
        exit(1);
    }
    return 0;
}
