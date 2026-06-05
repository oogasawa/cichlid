#include <iostream>
#include "PopulationTest.hpp"

#include <cichlid/cichlid.hpp>

using namespace CIC;


/* 2つのデームの間のmigrationをテストする */

void
PopulationTest::
test_migration1(void)
{
    const unsigned int DSIZE=100;
    const double       MIG_RATE=0.1;

    try {
        // set the parameters of Deme1.
        StableGeneFactory* pSGF1 = new StableGeneFactory;
        pSGF1->addAllele(1, 1.0);

        SimpleDiploidFactory* pDF1 = new SimpleDiploidFactory;
        pDF1->addGeneticElementFactory(pSGF1, "SG", BOTH);

        DemeFactory* pDemeF1 = new DemeFactory;
        pDemeF1->setOrganismFactory(pDF1);
        pDemeF1->setDemeSize(DSIZE);

        // set the parameters of Deme2.
        StableGeneFactory* pSGF2 = new StableGeneFactory;
        pSGF2->addAllele(2, 1.0);

        SimpleDiploidFactory* pDF2 = new SimpleDiploidFactory;
        pDF2->addGeneticElementFactory(pSGF2, "SG", BOTH);

        DemeFactory* pDemeF2 = new DemeFactory;
        pDemeF2->setOrganismFactory(pDF2);
        pDemeF2->setDemeSize(DSIZE);

        // set the total population.
        PopulationFactory* pPF = new PopulationFactory;
        pPF->addPopulationFactory(pDemeF1);
        pPF->addPopulationFactory(pDemeF2);

        Array2D<double> mig;
        mig.addElement(0, 1, MIG_RATE);
        pPF->setMigrationRates(mig);

        //        PRINT_DEBUG=true;
        //        DEBUG_DESTRUCTOR=true;
        Population* pPop = dynamic_cast<Population*>( pPF->getInstance("") );
        PRINT_DEBUG=false;
        DEBUG_DESTRUCTOR=false;
        CPPUNIT_ASSERT(pPop->nSubPopulations() == 2);
        CPPUNIT_ASSERT(pPop->size() == DSIZE*pPop->nSubPopulations());
        CPPUNIT_ASSERT(pPop->getSubPopulation(0)->size() == DSIZE);

        pPop->migrate();

//         cout << pPop->getSubPopulation(0)->size() << " " 
//              << pPop->getSubPopulation(1)->size() << endl;

        CPPUNIT_ASSERT(pPop->getSubPopulation(0)->size() == 90);
        CPPUNIT_ASSERT(pPop->getSubPopulation(1)->size() == 110);

    }
    catch (UTILS::RecoverableException& err) {
        cerr << err.report(__FILE__, __LINE__, "test_migration1") << endl;
        exit(1);
    }
}

void
PopulationTest::
test_breed1(void)
{
    const unsigned int DSIZE=100;
    const double       MIG_RATE=0.1;

    try {
        // set the parameters of Deme1.
        StableGeneFactory* pSGF1 = new StableGeneFactory;
        pSGF1->addAllele(1, 1.0);
        StableGeneFactory* pSGF2 = new StableGeneFactory;
        pSGF2->addAllele(2, 1.0);

        SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
        pDF->addGeneticElementFactory(pSGF1, "SG", MATERNAL);
        pDF->addGeneticElementFactory(pSGF2, "SG", PATERNAL);

        DemeFactory* pDemeF = new DemeFactory;
        pDemeF->setOrganismFactory(pDF);
        pDemeF->setDemeSize(DSIZE);


        // set the total population.
        PopulationFactory* pPF = new PopulationFactory;
        pPF->addPopulationFactory(pDemeF);
        pPF->addPopulationFactory(pDemeF);

//         Array2D<double> mig;
//         mig.addElement(0, 1, MIG_RATE);
//         pPF->setMigrationRates(mig);

        Population* pPop = dynamic_cast<Population*>( pPF->getInstance("") );
        Population* pPop2= dynamic_cast<Population*>( pPop->breed() );


        double het;
        CPPUNIT_ASSERT(heterozygosity(dynamic_cast<Deme*>( pPop->getSubPopulation(0) )) == 1.0);
        CPPUNIT_ASSERT(heterozygosity(dynamic_cast<Deme*>( pPop->getSubPopulation(1) )) == 1.0);
        het = heterozygosity(dynamic_cast<Deme*>( pPop2->getSubPopulation(0) ) );
        CPPUNIT_ASSERT(nearly_eq(het, 0.5, 0.05));
        het = heterozygosity(dynamic_cast<Deme*>( pPop2->getSubPopulation(1) ) );
        CPPUNIT_ASSERT(nearly_eq(het, 0.5, 0.05));

        //     CPPUNIT_ASSERT(pPop->getSubPopulation(0)->size() == (double)DSIZE*(1.0-MIG_RATE));
        //     CPPUNIT_ASSERT(pPop->getSubPopulation(1)->size() == (double)DSIZE*(1.0+MIG_RATE));

    }
    catch (UTILS::RecoverableException& err) {
        cerr << err.report(__FILE__, __LINE__, "test_migration1") << endl;
        exit(1);
    }

}

