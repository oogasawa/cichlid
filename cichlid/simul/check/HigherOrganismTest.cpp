
#define CICHLID_UNIT_TEST

#include <iostream>
#include <cichlid/cichlid.hpp>
#include "HigherOrganismTest.hpp"

using namespace CIC;

void
HigherOrganismTest::
test_constructor(void)
{
    try {
        StableGeneFactory* pSGF = new StableGeneFactory;
        pSGF->addAllele("D", 0.5);
        pSGF->addAllele("d", 0.5);
        
        GeneticElement* pSG = pSGF->getInstance("gene-1");

        HigherOrganism* pHOrg = new HigherOrganism("Taro");
        pHOrg->setGeneticElement(0, 0, pSG); // shallow copy.

        pSG = pSGF->getInstance("gene-1");
        pHOrg = new HigherOrganism("Giro");
        pHOrg->setGeneticElement(1, 0, pSG); // shallow copy.

        CPPUNIT_ASSERT(pHOrg->nLinkageGroups() == 1);
        CPPUNIT_ASSERT(pHOrg->getNuclearPhase() == 2);

        delete pHOrg;
        delete pSGF;
    }
    catch (const UTILS::RecoverableException& err) {
        DEBUG_OUT << err.report(__FILE__, __LINE__) << endl;
        throw;
    }

}

void
HigherOrganismTest::
test_getInstance(void)
{
    try {
        StableGeneFactory* pSGF = new StableGeneFactory;

        pSGF->addAllele("D", 0.5);
        pSGF->addAllele("d", 0.5);
        
        ChromosomeFactory* pCF = new ChromosomeFactory;
        pCF->addLocus("gene-1", 0.0, pSGF);
        pCF->addLocus("gene-3", 10.0, pSGF);
        pCF->addLocus("gene-2", 1.0, pSGF);
        pCF->addLocus("gene-a", -21.33, pSGF);
        
        DiploidFactory* pDF = new DiploidFactory;
        pDF->addGeneticElementFactory(pCF, BOTH);
        pDF->addLinkageGroupID("chrom1");

        Organism* pOrg = pDF->getInstance("who");

        HigherOrganism* pHOrg = dynamic_cast<HigherOrganism*>( pOrg );

        CPPUNIT_ASSERT(pOrg->getNuclearPhase() == 2);
        CPPUNIT_ASSERT(pOrg->nLinkageGroups() == 1);

        delete pDF;
        delete pOrg;

    }
    catch(UTILS::RecoverableException& err) {
        DEBUG_OUT << err.report(__FILE__, __LINE__) << endl;
        throw;
    }
}


void
HigherOrganismTest::
test_copulate(void)
{
    try {
        StableGeneFactory* pSGF = new StableGeneFactory;
        
        pSGF->addAllele("A", 0.5);
        pSGF->addAllele("a", 0.5);
        
        DiploidFactory* pDF = new DiploidFactory;
        pDF->addGeneticElementFactory(pSGF, BOTH);
        pDF->addLinkageGroupID("gene1");
        
        Organism* pMother = pDF->getInstance("mother");
        Organism* pFather = pDF->getInstance("father");

        Organism* pChimera = pMother->copulate(pFather);
        HigherOrganism* pHO = dynamic_cast<HigherOrganism*>(pChimera);

        CPPUNIT_ASSERT(pHO->nLinkageGroups() == 1);
        //        cout << pHO->asXML() << endl;

        delete pDF;
        delete pMother;
        delete pFather;
        delete pChimera;
    }
    catch (UTILS::RecoverableException& err) {
        DEBUG_OUT << err.report(__FILE__, __LINE__) << endl;
        throw;
    }
}

/* ヘテロ接合体が作る配偶子の頻度が正しいことをテストする。
 */
void
HigherOrganismTest::
test_meiosis(void)
{
    try {
        const unsigned int REP=100;

        ConstGeneFactory* pGF = new ConstGeneFactory;
        pGF->setAlleleID("A");        
        ConstGeneFactory* pGF2 = new ConstGeneFactory;
        pGF2->setAlleleID("a");

        DiploidFactory* pDF = new DiploidFactory;
        pDF->addGeneticElementFactory(pGF,  MATERNAL);
        pDF->addGeneticElementFactory(pGF2, PATERNAL);
        pDF->addLinkageGroupID("gene1");
        
        Organism* pMother = pDF->getInstance("eve");
        Organism* pEgg = 0;
        
        double count = 0.0;
        string mat;
        for (CIC::size_type i=0; i<REP; i++) { 
            pEgg = pMother->meiosis();        
            mat = pEgg->getGeneticElement(0, 0)->getValue();
            if (mat == "A")
                count++;
            delete pEgg;
        }
        CPPUNIT_ASSERT(nearly_eq( count/(double)REP, 0.5, 0.05 ));

        delete pDF;
        delete pMother;
        delete pGF;
        delete pGF2;
    }
    catch (UTILS::RecoverableException& err) {
        DEBUG_OUT << err.report(__FILE__, __LINE__) << endl;
        throw;
    }
}




/* ヘテロ接合体同士の交配による子どもの半数がまたヘテロ接合体となることをテストする。
 */
void
HigherOrganismTest::
test_copulate2(void)
{
    try {
        const unsigned int REP=100;

        ConstGeneFactory* pGF = new ConstGeneFactory;
        pGF->setAlleleID("A");        
        ConstGeneFactory* pGF2 = new ConstGeneFactory;
        pGF2->setAlleleID("a");

        DiploidFactory* pDF = new DiploidFactory;
        pDF->addGeneticElementFactory(pGF,  MATERNAL);
        pDF->addGeneticElementFactory(pGF2, PATERNAL);
        pDF->addLinkageGroupID("gene1");
        
        Organism* pMother = pDF->getInstance("mother");
        Organism* pFather = pDF->getInstance("father");

        Organism* pChild = 0;
        string mat, pat;
        double count = 0.0;
        for (CIC::size_type i=0; i<REP; i++) { 
            pChild = pMother->meiosis()->copulate(pFather->meiosis());
        
            mat = pChild->getGeneticElement(0, 0)->getValue();
            pat = pChild->getGeneticElement(1, 0)->getValue();
            if (mat != pat)
                count++;
        }
        CPPUNIT_ASSERT(nearly_eq( count/(double)REP, 0.5, 0.05 ));

        delete pDF;
        delete pMother;
        delete pFather;
        delete pChild;
        delete pGF;
        delete pGF2;
    }
    catch (UTILS::RecoverableException& err) {
        DEBUG_OUT << err.report(__FILE__, __LINE__) << endl;
        throw;
    }
}


void
HigherOrganismTest::
test_getGenotype(void)
{
    try {
        StableGeneFactory* pSGF = new StableGeneFactory;

        pSGF->addAllele("D", 0.5);
        pSGF->addAllele("d", 0.5);
        
        ChromosomeFactory* pCF = new ChromosomeFactory;
        pCF->addLocus("gene-1", 0.0, pSGF);
        pCF->addLocus("gene-3", 10.0, pSGF);
        pCF->addLocus("gene-2", 1.0, pSGF);
        pCF->addLocus("gene-a", -21.33, pSGF);
        
        DiploidFactory* pDF = new DiploidFactory;
        pDF->addGeneticElementFactory(pCF, BOTH);
        pDF->addLinkageGroupID("chrom1");

        Organism* pHO = pDF->getInstance("who");

        vector<string> IDs;
        IDs.push_back("gene-a");
        IDs.push_back("gene-1");
        genotype_type genotype = pHO->getGenotype(IDs);


        delete pDF;
        delete pHO;
    }
    catch (UTILS::RecoverableException& err) {
        DEBUG_OUT << err.report(__FILE__, __LINE__) << endl;
        throw;
    }
}
