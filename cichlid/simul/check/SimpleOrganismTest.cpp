
#define CICHLID_UNIT_TEST

#include <iostream>
#include <cichlid/cichlid.hpp>
#include "SimpleOrganismTest.hpp"

using namespace CIC;


/* コンストラクタを直接呼び出す。GeneticElementはdeep copyされているはず。*/
void
SimpleOrganismTest::
test_constructor1(void)
{
    try {
        StableGene* pSG1 = new StableGene("gene", 0);
        StableGene* pSG2 = new StableGene("gene", 1);

        SimpleOrganism* pOrg = new SimpleOrganism("Taro", pSG1, pSG2);
        delete pSG1;
        delete pSG2;
        

        CPPUNIT_ASSERT(pOrg->nLinkageGroups() == 1);
        CPPUNIT_ASSERT(pOrg->getNuclearPhase() == 2);
        GeneticElement* pGE = pOrg->getGeneticElement(0); // shallow copy.
        CPPUNIT_ASSERT(dynamic_cast<StableGene*>(pGE)->getAllele() == 0);
        pGE = pOrg->getGeneticElement(1); // shallow copy.
        CPPUNIT_ASSERT(dynamic_cast<StableGene*>(pGE)->getAllele() == 1);

        delete pOrg;

    }
    catch (const UTILS::RecoverableException& err) {
        DEBUG_OUT << err.report(__FILE__, __LINE__) << endl;
        throw;
    }

}

/* SimpleDiploidFactoryを使った、オブジェクト生成のテスト */
void
SimpleOrganismTest::
test_getInstance1(void)
{
    try {
        StableGeneFactory* pSGF1 = new StableGeneFactory;
        pSGF1->addAllele(0, 1.0);
        StableGeneFactory* pSGF2 = new StableGeneFactory;
        pSGF2->addAllele(1, 1.0);

        SimpleDiploidFactory* pSDF = new SimpleDiploidFactory;
        pSDF->addGeneticElementFactory(pSGF1, "gene", MATERNAL);
        pSDF->addGeneticElementFactory(pSGF2, "gene", PATERNAL);

        Organism* pORG = pSDF->getInstance("Taro");
        delete pSDF;
        delete pSGF1;
        delete pSGF2;
        
        SimpleOrganism* pOrg = dynamic_cast<SimpleOrganism*>(pORG);

        CPPUNIT_ASSERT(pOrg->nLinkageGroups() == 1);
        CPPUNIT_ASSERT(pOrg->getNuclearPhase() == 2);
        GeneticElement* pGE = pOrg->getGeneticElement(0); // shallow copy.
        CPPUNIT_ASSERT(dynamic_cast<StableGene*>(pGE)->getAllele() == 0);
        pGE = pOrg->getGeneticElement(1); // shallow copy.
        CPPUNIT_ASSERT(dynamic_cast<StableGene*>(pGE)->getAllele() == 1);

        delete pOrg;

    }
    catch (const UTILS::RecoverableException& err) {
        DEBUG_OUT << err.report(__FILE__, __LINE__) << endl;
        throw;
    }

}



// void
// SimpleOrganismTest::
// test_getInstance(void)
// {
//     try {
//         StableGeneFactory* pSGF = new StableGeneFactory;

//         pSGF->addAllele("D", 0.5);
//         pSGF->addAllele("d", 0.5);
        
//         ChromosomeFactory* pCF = new ChromosomeFactory;
//         pCF->addLocus("gene-1", 0.0, pSGF);
//         pCF->addLocus("gene-3", 10.0, pSGF);
//         pCF->addLocus("gene-2", 1.0, pSGF);
//         pCF->addLocus("gene-a", -21.33, pSGF);
        
//         DiploidFactory* pDF = new DiploidFactory;
//         pDF->addGeneticElementFactory(pCF, BOTH);
//         pDF->addLinkageGroupID("chrom1");

//         Organism* pOrg = pDF->getInstance("who");

//         SimpleOrganism* pHOrg = dynamic_cast<SimpleOrganism*>( pOrg );

//         CPPUNIT_ASSERT(pOrg->getNuclearPhase() == 2);
//         CPPUNIT_ASSERT(pOrg->nLinkageGroups() == 1);

//         delete pDF;
//         delete pOrg;

//     }
//     catch(UTILS::RecoverableException& err) {
//         DEBUG_OUT << err.report(__FILE__, __LINE__) << endl;
//         throw;
//     }
// }




/* ヘテロ接合体が作る配偶子の頻度が正しいことをテストする。*/

void
SimpleOrganismTest::
test_meiosis(void)
{
    try {
        const unsigned int REP=1000;
        
        // ヘテロ接合体を作る。
        StableGeneFactory* pGF = new StableGeneFactory;
        pGF->addAllele(0, 1.0);        
        StableGeneFactory* pGF2 = new StableGeneFactory;
        pGF2->addAllele(1, 1.0);
        
        SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
        pDF->addGeneticElementFactory(pGF,  "gene", MATERNAL);
        pDF->addGeneticElementFactory(pGF2, "gene", PATERNAL);
        
        Organism* pMother = pDF->getInstance("eve");
        SimpleOrganism* pEgg = 0;
        
        double count = 0.0;
        int mat;
        for (CIC::size_type i=0; i<REP; i++) { 
            pEgg = dynamic_cast<SimpleOrganism*>(pMother->meiosis());
            mat = dynamic_cast<StableGene*>(pEgg->getGeneticElement(0))
                ->getAllele();
            if (mat == 0)
                count++;
            delete pEgg;
        }

        //        cout << count/REP << flush;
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


/* ヘテロ接合体同士の交配による子どもの半数がまたヘテロ接合体となることをテストする。*/

void
SimpleOrganismTest::
test_copulate1(void)
{
    try {
        const unsigned int REP=500;

        // ヘテロ接合体を作る。
        StableGeneFactory* pGF = new StableGeneFactory;
        pGF->addAllele(0, 1.0);        
        StableGeneFactory* pGF2 = new StableGeneFactory;
        pGF2->addAllele(1, 1.0);
        
        SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
        pDF->addGeneticElementFactory(pGF,  "gene", MATERNAL);
        pDF->addGeneticElementFactory(pGF2, "gene", PATERNAL);
        
        Organism* pMother = pDF->getInstance("mother");
        Organism* pFather = pDF->getInstance("father");

        Organism* pChild = 0;
        SimpleOrganism *pSO = 0;
        int mat, pat;
        double count = 0.0;
        for (CIC::size_type i=0; i<REP; i++) { 
            pChild = pMother->meiosis()->copulate(pFather->meiosis());
            pSO = dynamic_cast<SimpleOrganism*>(pChild);
            mat = dynamic_cast<StableGene*>(pSO->getGeneticElement(0))
                ->getAllele();
            pat = dynamic_cast<StableGene*>(pSO->getGeneticElement(1))
                ->getAllele();
            if (mat != pat)
                count++;
        }

        //        cout << count/REP << flush;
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
SimpleOrganismTest::
test_copulate2(void)
{

    const double SPACE=2.0;
    const double POS  =3.5;
    const int    MARKER=10;
    const int    REP   = 3;

    // set simulation conditions.
    StableGeneFactory *pSF = new StableGeneFactory;
    pSF->addAllele(0, 0.1);
    pSF->addAllele(1, 0.9);

    StableGeneFactory *pMarker = new StableGeneFactory;
    pMarker->addAllele(0, 0.5);
    pMarker->addAllele(1, 0.5);
        
    ChromosomeFactory* pChrom = new ChromosomeFactory;
    for (CIC::size_type i=0; i<MARKER; i++)
        pChrom->addLocus(pMarker, "MK-"+UTILS::toString(i), i*SPACE);        
    pChrom->addLocus(pSF, "T", POS);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pChrom, "ch1", BOTH);

    Organism* pFather = pDF->getInstance("father");
    Organism* pMother = pDF->getInstance("mother");
    
    Organism* pEgg = pMother->meiosis();
    Organism* pSperm = pFather->meiosis();
    Organism* pChild = pEgg->copulate(pSperm); // make new object.

    //    cout << pChild->asXML() << endl;

}


/*
void
SimpleOrganismTest::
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
*/
