#include <iostream>

#include <cichlid/cichlid.hpp>
#include "ChromosomeTest.hpp"

using namespace CIC;

void
ChromosomeTest::
test_GeneID(void)
{

    GeneticElementFactory* pGE = new StableGeneFactory;

    StableGeneFactory* pGF = dynamic_cast<StableGeneFactory*>(pGE); 

    pGF->addAllele(0, 0.5);
    pGF->addAllele(1, 0.5);
    
    ChromosomeFactory* pCF = new ChromosomeFactory;
    pCF->addLocus(pGF, "gene-1", 0.0);
    pCF->addLocus(pGF, "gene-3", 10.0);
    pCF->addLocus(pGF, "gene-2", 1.0);
    pCF->addLocus(pGF, "gene-a", -21.33);
    
    GeneticElement* pGE2 = pCF->getInstance("linkage group 1");     
    Chromosome*     pChrom = dynamic_cast<Chromosome*>(pGE2);

    CPPUNIT_ASSERT(pChrom->getElement((index_type)0)->getName() == "gene-a");
    CPPUNIT_ASSERT(pChrom->getElement((index_type)1)->getName() == "gene-1");
    CPPUNIT_ASSERT(pChrom->getElement((index_type)2)->getName() == "gene-2");
    CPPUNIT_ASSERT(pChrom->getElement((index_type)3)->getName() == "gene-3");

    delete pChrom;
    delete pCF;
    delete pGF;
}


void
ChromosomeTest::
test_constructor(void)
{

    GeneticElementFactory* pGE = new StableGeneFactory;

    StableGeneFactory* pGF = dynamic_cast<StableGeneFactory*>(pGE); 

    pGF->addAllele(0, 0.5);
    pGF->addAllele(1, 0.5);
    
    ChromosomeFactory* pCF = new ChromosomeFactory;
    pCF->addLocus(pGF, "gene-1", 0.0);
    pCF->addLocus(pGF, "gene-3", 10.0);
    pCF->addLocus(pGF, "gene-2", 1.0);
    pCF->addLocus(pGF, "gene-a", -21.33);
    
    Chromosome* pChrom = 0; 

    GeneticElement* pLoc1;
    GeneticElement* pLoc2;    
    StableGene*           pGene1;
    StableGene*           pGene2;
    int total = 10000;
    int sum = 0;
    for (int i=0; i<total; i++) {

        pChrom = dynamic_cast<Chromosome*>( pCF->getInstance("linkage group 1") );

        pLoc1 = pChrom->getElement(0);
        pLoc2 = pChrom->getElement(1);

        pGene1 = dynamic_cast<StableGene*>(pLoc1);
        pGene2 = dynamic_cast<StableGene*>(pLoc2);

        if (pGene1->getAllele() == 0 && pGene2->getAllele() == 0)
            sum++;

        delete pChrom;
    }
    // 
    CPPUNIT_ASSERT( UTILS::nearly_eq( 0.25, (double)sum/total, 0.01) );

    delete pCF;
    delete pGF;
}


void
ChromosomeTest::
test_recombination(void)
{

    const unsigned int REP=2000;

    try {
        /* Make a chromosome (pChrom1). */
        StableGeneFactory* pCGF1 = new StableGeneFactory;    
        pCGF1->addAllele(0, 1.0);

        ChromosomeFactory* pCF1 = new ChromosomeFactory;
        pCF1->addLocus(pCGF1, "gene0", 0.0 );
        pCF1->addLocus(pCGF1, "gene1", 20.0 );
        pCF1->addLocus(pCGF1, "gene2", 40.0 );
        pCF1->addLocus(pCGF1, "gene3", 60.0 );
        pCF1->addLocus(pCGF1, "gene4", 80.0 );

        /* Make another chromosome (pChrom2). */
        StableGeneFactory* pCGF2 = new StableGeneFactory;
        pCGF2->addAllele(1, 1.0);

        ChromosomeFactory* pCF2 = new ChromosomeFactory;
        pCF2->addLocus(pCGF2, "gene0", 0.0 );
        pCF2->addLocus(pCGF2, "gene1", 20.0 );
        pCF2->addLocus(pCGF2, "gene2", 40.0 );
        pCF2->addLocus(pCGF2, "gene3", 60.0 );
        pCF2->addLocus(pCGF2, "gene4", 80.0 );    

        Chromosome* pChrom1 = dynamic_cast<Chromosome*>( pCF1->getInstance("linkage group 1") );     
        Chromosome* pChrom2 = dynamic_cast<Chromosome*>( pCF2->getInstance("linkage group 1") );     
    
        vector<index_type> l(5, 0);
        vector<double>     c(4, 0.0);
        GeneticElement* pGE=0;
        GeneticElement* pSGE=0;
        for (int i=0; i<REP; i++) {
            pGE = pChrom1->recombinate(pChrom2);

            if (pGE == 0) {
                UTILS::RecoverableException err(UTILS::Exception::RUNTIME,
                                                __FILE__, __LINE__);
                err.addMessage("pGE==0");
                throw err;
            }


            l[0] = pGE->searchGeneticElement("gene0")->getAllele();
            l[1] = pGE->searchGeneticElement("gene1")->getAllele();
            l[2] = pGE->searchGeneticElement("gene2")->getAllele();
            l[3] = pGE->searchGeneticElement("gene3")->getAllele();
            l[4] = pGE->searchGeneticElement("gene4")->getAllele();

            if (l[0] != l[1])
                c[0]++;
            if (l[0] != l[2])
                c[1]++;
            if (l[0] != l[3])
                c[2]++;
            if (l[0] != l[4])
                c[3]++;
            delete pGE;
            pGE = 0;
        }
        divide(c, (double)REP);

//         cout << UTILS::toString(c, " ") << flush;
//         cout << " ";
//         cout << Haldane_rate(0.2) << " ";
//         cout << Haldane_rate(0.4) << " ";
//         cout << Haldane_rate(0.6) << " ";
//         cout << Haldane_rate(0.8) << flush;
        CPPUNIT_ASSERT( nearly_eq(c[0], Haldane_rate(0.2), 0.05) );
        CPPUNIT_ASSERT( nearly_eq(c[1], Haldane_rate(0.4), 0.05) );
        CPPUNIT_ASSERT( nearly_eq(c[2], Haldane_rate(0.6), 0.05) );
        CPPUNIT_ASSERT( nearly_eq(c[2], Haldane_rate(0.8), 0.05) );

        //    cout << pGE->asXML() << endl;

        delete pChrom1;
        delete pChrom2;
        delete pCF1;
        delete pCF2;
        delete pCGF1;
        delete pCGF2;
    }
    catch (UTILS::RecoverableException& err) {
        cerr << err.report(__FILE__, __LINE__, "main") << endl;
        exit(1);
    }
}


