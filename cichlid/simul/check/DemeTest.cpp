#include <iostream>
#include "DemeTest.hpp"

#include <cichlid/cichlid.hpp>

using namespace CIC;


/*  Construct and destruct a Deme that consists of 
    only one HigherOrganism object.
    The HigherOrganism object have a pair of 
    ConstGene objects. */

void
DemeTest::
test_ConstGeneDeme1(void)
{
    const unsigned int POPULATION_SIZE = 1;

    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pGF, "gene", BOTH);
    CPPUNIT_ASSERT(pDF->nLinkageGroups() == 1);

    //    UTILS::PRINT_DEBUG=true;
    DemeFactory* pDemeF = new DemeFactory();
    pDemeF->setDemeSize(1);
    pDemeF->setOrganismFactory(pDF);
    //    cout << "\n" << pDemeF->asXML() << endl;
    CPPUNIT_ASSERT(pDemeF->getDemeSize() == POPULATION_SIZE);

    Deme* pPop = dynamic_cast<Deme*>( pDemeF->getInstance("adam") );
    //    cout << pPop->size() << endl;
    //    cout << pPop->asXML() << endl;
    CPPUNIT_ASSERT(pPop->size() == POPULATION_SIZE);
    UTILS::PRINT_DEBUG=false;

    Organism* pOrg = 0;
    pOrg = pPop->getMember(0); // shallow copy.
    CPPUNIT_ASSERT(pOrg->nLinkageGroups() == 1);
    CPPUNIT_ASSERT(pOrg->getNuclearPhase() == 2);

    GeneticElement* pGE = 0;
    pGE=pOrg->getGeneticElement(0, 0);
    CPPUNIT_ASSERT(dynamic_cast<StableGene*>(pGE)->getAllele() == 0);

    delete pPop; pPop=0;
    delete pDF;  pDF=0;
    delete pGF;  pGF=0;
}



/* 100個体のヘテロ接合体からなる集団を生成し、
 * 一回random matingを行う。
 * 次世代がHardy-Weinberg平衡に達していることを確かめる。
 */
void
DemeTest::
test_ConstGeneDeme2(void)
{
    const unsigned int POPULATION_SIZE = 100;

    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);
    StableGeneFactory* pGF2 = new StableGeneFactory;
    pGF2->addAllele(1, 1.0);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pGF, "gene", PATERNAL);
    pDF->addGeneticElementFactory(pGF2, "gene", MATERNAL);
    CPPUNIT_ASSERT(pDF->nLinkageGroups() == 1);

    DemeFactory* pDemeF = new DemeFactory();
    pDemeF->setDemeSize(POPULATION_SIZE);
    pDemeF->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF->getDemeSize() == POPULATION_SIZE);

    Deme* pPop = dynamic_cast<Deme*>( pDemeF->getInstance("adam") );
    CPPUNIT_ASSERT(pPop->size() == POPULATION_SIZE);
    CPPUNIT_ASSERT(heterozygosity(pPop) == 1.0);

    AbstractPopulation* pPop2 = pPop->breed();
    Deme* pDeme = dynamic_cast<Deme*>( pPop2 );
    //    cout << pDeme->size() << endl;
    //    cout << pDeme->getDemeSize() << endl;
    CPPUNIT_ASSERT(pDeme->size() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pDeme->getDemeSize() == POPULATION_SIZE);
    //    cout << heterozygosity(dynamic_cast<Deme*>(pPop2)) << flush;
    CPPUNIT_ASSERT(nearly_eq(heterozygosity(pDeme), 0.5, 0.08));


    delete pPop; pPop=0;
    delete pPop2; pPop2=0;
    delete pDF;  pDF=0;
    delete pGF;  pGF=0;
    delete pGF2; pGF2=0;
}



/* 10個体のヘテロ接合体からなる集団を生成し、
 * 10回random matingを行う。
 */
void
DemeTest::
test_ConstGeneDeme3(void)
{
    const unsigned int POPULATION_SIZE = 10;
    const unsigned int GENERATIONS=10;

    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);
    StableGeneFactory* pGF2 = new StableGeneFactory;
    pGF2->addAllele(1, 1.0);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pGF, "gene", PATERNAL);
    pDF->addGeneticElementFactory(pGF2, "gene", MATERNAL);
    CPPUNIT_ASSERT(pDF->nLinkageGroups() == 1);

    DemeFactory* pDemeF = new DemeFactory();
    pDemeF->setDemeSize(POPULATION_SIZE);
    pDemeF->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF->getDemeSize() == POPULATION_SIZE);

    AbstractPopulation* pPop = pDemeF->getInstance("adam");
    AbstractPopulation* pPop2 = 0;

    double het;
    for (CIC::size_type i=0; i<GENERATIONS; i++) {

        pPop2 = pPop->breed();
	Deme* pDeme = dynamic_cast<Deme*>(pPop2);
	// cout << i << "  " << heterozygosity(pDeme) << endl;
	het = heterozygosity(pDeme);
      	CPPUNIT_ASSERT(het >= 0.0 && het <= 1.0);
	//        cout << pPop2->asXML() << endl;

        delete pPop;
        pPop=pPop2;
    }

    delete pDF;  pDF=0;
    delete pGF;  pGF=0;
    delete pGF2; pGF2=0;
}


/* 0個体からなる集団から、0個体を移出させる。
 */
void
DemeTest::
test_emigrate0(void)
{
    const unsigned int POPULATION_SIZE = 0;
    const unsigned int GENERATIONS=10;

    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pGF, "a gene", BOTH);

    DemeFactory* pDemeF = new DemeFactory();
    pDemeF->setDemeSize(POPULATION_SIZE);
    pDemeF->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF->getDemeSize() == POPULATION_SIZE);

    vector<Organism*> refugee;
    AbstractPopulation* pPop = pDemeF->getInstance("adam");
    Deme* pDeme = dynamic_cast<Deme*>(pPop);
    CPPUNIT_ASSERT(pPop->size() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pDeme->getDemeSize() == POPULATION_SIZE);
    refugee = pPop->emigrate(0);

    CPPUNIT_ASSERT(refugee.size()==0);
    CPPUNIT_ASSERT(pPop->size()==0);

    delete pPop;
    delete pDemeF;
    delete pDF;  pDF=0;
    delete pGF;  pGF=0;
 
}


/* 1個体からなる集団から、0個体を移出させる。
 */
void
DemeTest::
test_emigrate1a(void)
{
    const unsigned int POPULATION_SIZE = 1;
    const unsigned int GENERATIONS=10;
    const unsigned int REFUGEES=0;

    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pGF, "a gene", BOTH);

    DemeFactory* pDemeF = new DemeFactory();
    pDemeF->setDemeSize(POPULATION_SIZE);
    pDemeF->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF->getDemeSize() == POPULATION_SIZE);

    vector<Organism*> refugee;
    AbstractPopulation* pPop = pDemeF->getInstance("adam");
    Deme* pDeme = dynamic_cast<Deme*>(pPop);
    CPPUNIT_ASSERT(pPop->size() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pDeme->getDemeSize() == POPULATION_SIZE);
    refugee = pPop->emigrate(REFUGEES);

    CPPUNIT_ASSERT(refugee.size()==REFUGEES);
    CPPUNIT_ASSERT(pPop->size()==POPULATION_SIZE-REFUGEES);

    delete pPop;
    delete pDemeF;
    delete pDF;  pDF=0;
    delete pGF;  pGF=0;
 
}


/* 1個体からなる集団から、1個体を移出させる。
 */
void
DemeTest::
test_emigrate1b(void)
{
    const unsigned int POPULATION_SIZE = 1;
    const unsigned int GENERATIONS=10;
    const unsigned int REFUGEES=1;

    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pGF, "a gene",BOTH);

    DemeFactory* pDemeF = new DemeFactory();
    pDemeF->setDemeSize(POPULATION_SIZE);
    pDemeF->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF->getDemeSize() == POPULATION_SIZE);

    vector<Organism*> refugee;
    AbstractPopulation* pPop = pDemeF->getInstance("adam");
    Deme* pDeme = dynamic_cast<Deme*>(pPop);
    CPPUNIT_ASSERT(pPop->size() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pDeme->getDemeSize() == POPULATION_SIZE);

    //    UTILS::PRINT_DEBUG=true;
    refugee = pPop->emigrate(REFUGEES);
    UTILS::PRINT_DEBUG=false;

    CPPUNIT_ASSERT(refugee.size()==REFUGEES);
    CPPUNIT_ASSERT(pPop->size()==POPULATION_SIZE-REFUGEES);


    delete pPop;
    delete pDemeF;
    delete pDF;  pDF=0;
    delete pGF;  pGF=0;
 
}

/* 2個体からなる集団から、1個体を移出させる。
 */
void
DemeTest::
test_emigrate2a(void)
{
    const unsigned int POPULATION_SIZE = 2;
    const unsigned int GENERATIONS=10;
    const unsigned int REFUGEES=1;

    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pGF, "a gene", BOTH);

    DemeFactory* pDemeF = new DemeFactory();
    pDemeF->setDemeSize(POPULATION_SIZE);
    pDemeF->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF->getDemeSize() == POPULATION_SIZE);

    vector<Organism*> refugee;
    AbstractPopulation* pPop = pDemeF->getInstance("adam");
    Deme* pDeme = dynamic_cast<Deme*>(pPop);
    CPPUNIT_ASSERT(pPop->size() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pDeme->getDemeSize() == POPULATION_SIZE);

    //    UTILS::PRINT_DEBUG=true;
    refugee = pPop->emigrate(REFUGEES);
    UTILS::PRINT_DEBUG=false;

    CPPUNIT_ASSERT(refugee.size()==REFUGEES);
    CPPUNIT_ASSERT(pPop->size()==POPULATION_SIZE-REFUGEES);


    delete pPop;
    delete pDemeF;
    delete pDF;  pDF=0;
    delete pGF;  pGF=0;
 
}

/* 2個体からなる集団から、2個体を移出させる。
 */
void
DemeTest::
test_emigrate2b(void)
{
    const unsigned int POPULATION_SIZE = 2;
    const unsigned int GENERATIONS=10;
    const unsigned int REFUGEES=2;

    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pGF, "a gene", BOTH);

    DemeFactory* pDemeF = new DemeFactory();
    pDemeF->setDemeSize(POPULATION_SIZE);
    pDemeF->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF->getDemeSize() == POPULATION_SIZE);

    vector<Organism*> refugee;
    AbstractPopulation* pPop = pDemeF->getInstance("adam");
    Deme* pDeme = dynamic_cast<Deme*>(pPop);
    CPPUNIT_ASSERT(pPop->size() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pDeme->getDemeSize() == POPULATION_SIZE);

    //    UTILS::PRINT_DEBUG=true;
    refugee = pPop->emigrate(REFUGEES);
    UTILS::PRINT_DEBUG=false;

    CPPUNIT_ASSERT(refugee.size()==REFUGEES);
    CPPUNIT_ASSERT(pPop->size()==POPULATION_SIZE-REFUGEES);


    delete pPop;
    delete pDemeF;
    delete pDF;  pDF=0;
    delete pGF;  pGF=0;
 
}



/* 0個体からなる集団に、0個体を移入させる。
 */
void
DemeTest::
test_immigrate0(void)
{
    const unsigned int POPULATION_SIZE = 0;
    const unsigned int GENERATIONS=10;
    const unsigned int REFUGEES=0;

    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pGF, "a gene",BOTH);

    DemeFactory* pDemeF = new DemeFactory();
    pDemeF->setDemeSize(POPULATION_SIZE);
    pDemeF->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF->getDemeSize() == POPULATION_SIZE);

    vector<Organism*> refugee;
    AbstractPopulation* pPop = pDemeF->getInstance("adam");
    Deme* pDeme = dynamic_cast<Deme*>(pPop);
    CPPUNIT_ASSERT(pPop->size() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pDeme->getDemeSize() == POPULATION_SIZE);
    pPop->immigrate(refugee);

    CPPUNIT_ASSERT(pPop->size()==POPULATION_SIZE+REFUGEES);

    delete pPop;
    delete pDemeF;
    delete pDF;  pDF=0;
    delete pGF;  pGF=0;
 
}


/* 0個体からなる集団に、1個体を移入させる。
 */
void
DemeTest::
test_immigrate1a(void)
{
    const unsigned int POPULATION_SIZE = 1;
    const unsigned int GENERATIONS=10;
    const unsigned int REFUGEES=1;

    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pGF, "a gene", BOTH);

    DemeFactory* pDemeF = new DemeFactory();
    pDemeF->setDemeSize(POPULATION_SIZE);
    pDemeF->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF->getDemeSize() == POPULATION_SIZE);

    DemeFactory* pDemeF2 = new DemeFactory();
    pDemeF2->setDemeSize(0);
    pDemeF2->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF2->getDemeSize() == 0);

    vector<Organism*> refugee;
    AbstractPopulation* pPop1 = pDemeF->getInstance("adam");
    AbstractPopulation* pPop2 = pDemeF2->getInstance("adam");
    Deme* pDeme = dynamic_cast<Deme*>(pPop1);
    CPPUNIT_ASSERT(pPop1->size() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pDeme->getDemeSize() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pPop2->size() == 0);
    refugee = pPop1->emigrate(REFUGEES);
    pPop2->immigrate(refugee);

    CPPUNIT_ASSERT(refugee.size()==REFUGEES);
    CPPUNIT_ASSERT(pPop1->size()==POPULATION_SIZE-REFUGEES);
    CPPUNIT_ASSERT(pPop2->size()==REFUGEES);

    delete pPop1;
    delete pPop2;
    delete pDemeF;
    delete pDemeF2;
    delete pDF;  pDF=0;
    delete pGF;  pGF=0;
 
}


/* 2個体からなる集団から、0個体からなる集団に、1個体を移住させたあと、1回breedする。
 */
void
DemeTest::
test_immigrate2(void)
{
    const unsigned int POPULATION_SIZE = 2;
    const unsigned int GENERATIONS=10;
    const unsigned int REFUGEES=1;

    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);

    SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
    pDF->addGeneticElementFactory(pGF, "a gene", BOTH);

    DemeFactory* pDemeF = new DemeFactory();
    pDemeF->setDemeSize(POPULATION_SIZE);
    pDemeF->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF->getDemeSize() == POPULATION_SIZE);

    DemeFactory* pDemeF2 = new DemeFactory();
    pDemeF2->setDemeSize(0);
    pDemeF2->setOrganismFactory(pDF);
    CPPUNIT_ASSERT(pDemeF2->getDemeSize() == 0);

    vector<Organism*> refugee;
    AbstractPopulation* pPop1 = pDemeF->getInstance("adam");
    AbstractPopulation* pPop2 = pDemeF2->getInstance("adam");
    Deme* pDeme1 = dynamic_cast<Deme*>(pPop1);
    Deme* pDeme2 = dynamic_cast<Deme*>(pPop2);
    CPPUNIT_ASSERT(pPop1->size() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pDeme1->getDemeSize() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pPop2->size() == 0);
    refugee = pPop1->emigrate(REFUGEES);
    pPop2->immigrate(refugee);

    CPPUNIT_ASSERT(refugee.size()==REFUGEES);
    CPPUNIT_ASSERT(pPop1->size()==POPULATION_SIZE-REFUGEES);
    CPPUNIT_ASSERT(pPop2->size()==REFUGEES);

    // breeding.
    pDeme1->setDemeSize(POPULATION_SIZE);
    pDeme2->setDemeSize(POPULATION_SIZE);
    AbstractPopulation* pPop1a = pDeme1->breed();
    AbstractPopulation* pPop2a = pDeme2->breed();
    CPPUNIT_ASSERT(pPop1a->size() == POPULATION_SIZE);
    CPPUNIT_ASSERT(pPop2a->size() == POPULATION_SIZE);    

    //cout << "\n";
    //    cout << pPop1a->asXML() << endl;;
    //    cout << pPop2a->asXML() << endl;;

    delete pPop1;
    delete pPop2;
    delete pDemeF;
    delete pDemeF2;
    delete pDF;  pDF=0;
    delete pGF;  pGF=0;
 
}

/*
 
 */
void
DemeTest::
test_getInstance0(void)
{
    const unsigned int DEME_SIZE=0;
    const double       MIGRATION_RATE=0.0;


    // 遺伝子のパラメータ設定
    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);


    // 個体のパラメータ設定
    SimpleDiploidFactory* pDF1 = new SimpleDiploidFactory();
    pDF1->addGeneticElementFactory(pGF, "a gene", BOTH);

    
    // 分集団(Deme)のパラメータ設定
    DemeFactory* pDemeF1 = new DemeFactory();
    pDemeF1->setOrganismFactory(pDF1);
    pDemeF1->setDemeSize(DEME_SIZE);
      
    AbstractPopulation* pPop = pDemeF1->getInstance("0");
    AbstractPopulation* pPop2 = pDemeF1->getInstance("0");
    CPPUNIT_ASSERT(pPop->size() == DEME_SIZE);
    CPPUNIT_ASSERT(pPop2->size() == DEME_SIZE);

    delete pPop;
    delete pPop2;

}
