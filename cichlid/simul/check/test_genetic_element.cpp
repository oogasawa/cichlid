
#define UNIT_TEST

#include <cichlid/cichlid.hpp>
#include <cppunit/TextTestRunner.h>
//#include <cppunit/ui/text/TestRunner.h>
#include "ChromosomeTest.hpp"
#include "ChromosomeFactoryTest.hpp"
// #include "DemeTest.hpp"
// #include "DiploidFactoryTest.hpp"
// #include "GeneFactoryImplTest.hpp"
#include "GeneTest.hpp"
#include "InfiniteAlleleGeneTest.hpp"
// #include "HeterogeneityTest.hpp"
// #include "IdentifiersTest.hpp"
#include "InfiniteSiteModelTest.hpp"
// #include "HigherOrganismTest.hpp"
// #include "PedigreeTest.hpp"
// #include "PoolTest.hpp"
// #include "PopulationTest.hpp"


using namespace CppUnit;

int main(int argc, char* argv[])
{

    try {

        UTILS::set_seed((unsigned long int)3);

        CppUnit::TextTestRunner runner;
        runner.addTest(GeneTest::suite());
        runner.addTest(InfiniteAlleleGeneTest::suite());
        runner.addTest(InfiniteSiteModelTest::suite());
        runner.addTest(ChromosomeTest::suite());
        runner.addTest(ChromosomeFactoryTest::suite());

//         runner.addTest(IdentifiersTest::suite());
        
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
