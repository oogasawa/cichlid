
#define UNIT_TEST

#include <cichlid/cichlid.hpp>
#include <cppunit/TextTestRunner.h>
#include "DemeTest.hpp"
#include "PedigreeTest.hpp"
#include "PhenotypeTest.hpp"
#include "PopulationTest.hpp"


using namespace CppUnit;


double 
heterozygosity(const Deme* pDeme)
{
    int maternal, paternal;
    StableGene *pMG, *pFG;
    double count=0.0;
    for (CIC::size_type i=0; i<pDeme->size(); i++) {
        pMG = dynamic_cast<StableGene*>(pDeme->getMember(i)->getGeneticElement(0, 0));
        pFG = dynamic_cast<StableGene*>(pDeme->getMember(i)->getGeneticElement(1, 0));
        maternal = pMG->getAllele();
        paternal = pFG->getAllele();
        if (maternal != paternal)
            count++;
    }
    return count/(double)pDeme->size();
}


int main(int argc, char* argv[])
{

    try {

        UTILS::set_seed((unsigned long int)3);

        CppUnit::TextTestRunner runner;
         runner.addTest(DemeTest::suite());
         runner.addTest(PopulationTest::suite());
         runner.addTest(PedigreeTest::suite());
         runner.addTest(PhenotypeTest::suite());
        runner.run("", false);
    }
    catch (UTILS::RecoverableException& err) {
        cerr << err.report(__FILE__, __LINE__, "main") << endl;
        exit(1);
    }

    return 0;
}
