#include <unistd.h>
#include <iostream>
#include <cichlid/cichlid.hpp>

#include "InfiniteSiteModelTest.hpp"

using namespace CIC;

/* segregation siteを持たない
   2つのInfiniteSiteModelオブジェクトに対するテスト */
void
InfiniteSiteModelTest::
test_countMismatch0(void)
{

    const double LEN = 20.0;
    const double MU  = 0.1;
    vector<double> dummy;

    IsmRecFactory* pISCF = new IsmRecFactory;
    pISCF->setChromosomeLength(LEN);
    pISCF->setMutationRate(MU);
    
    InfiniteSiteModel* pChrom1 = dynamic_cast<InfiniteSiteModel*>( pISCF->getInstance("one") );
    InfiniteSiteModel* pChrom2 = dynamic_cast<InfiniteSiteModel*>( pISCF->getInstance("two") );

    unsigned int mismatch = countMismatch(pChrom1, pChrom2);
    CPPUNIT_ASSERT(mismatch == 0);

    delete pChrom1; delete pChrom2;
}

/* segregation siteを１個だけ持つ
   2つのInfiniteSiteModelオブジェクトに対するテスト */
void
InfiniteSiteModelTest::
test_countMismatch1(void)
{
    const double LEN = 20.0;
    const double MU  = 0.1;
    set<double> d1, d2;
    d2.insert(1.0);

    IsmRecFactory* pISCF = new IsmRecFactory;
    pISCF->setChromosomeLength(LEN);
    pISCF->setMutationRate(MU);

    InfiniteSiteModel* pChrom1 
        = new IsmRec("one", pISCF, d1);
    InfiniteSiteModel* pChrom2
        = new IsmRec("one", pISCF, d2);
    
    unsigned int mismatch = countMismatch(pChrom1, pChrom2);
    CPPUNIT_ASSERT(mismatch == 1);
    mismatch = countMismatch(pChrom1, pChrom2);
    CPPUNIT_ASSERT(mismatch == 1);

    delete pChrom1; delete pChrom2;
}


/* segregation siteを1個ずつ持つ
   2つのInfiniteSiteModelオブジェクトに対するテスト */
void
InfiniteSiteModelTest::
test_countMismatch2(void)
{
    const double LEN = 20.0;
    const double MU  = 0.1;
    set<double> d1, d2;
    d1.insert(10.0);
    d2.insert(1.0);

    IsmRecFactory* pISCF = new IsmRecFactory;
    pISCF->setChromosomeLength(LEN);
    pISCF->setMutationRate(MU);

    InfiniteSiteModel* pChrom1 
        = new IsmRec("one", pISCF, d1);
    InfiniteSiteModel* pChrom2
        = new IsmRec("one", pISCF, d2);

    unsigned int mismatch = countMismatch(pChrom1, pChrom2);
    CPPUNIT_ASSERT(mismatch == 2);
    mismatch = countMismatch(pChrom1, pChrom2);

    //cout << mismatch << flush;
    CPPUNIT_ASSERT(mismatch == 2);

    delete pChrom1; delete pChrom2;
}

/* 共通のsegregation siteを1個と、異なるsiteを1個持つ
   2つのInfiniteSiteModelオブジェクトに対するテスト */
void
InfiniteSiteModelTest::
test_countMismatch3(void)
{
    const double LEN = 20.0;
    const double MU  = 0.1;
    set<double> d1, d2;
    d1.insert(1.0);
    d1.insert(10.0);
    d2.insert(1.0);

    IsmRecFactory* pISCF = new IsmRecFactory;
    pISCF->setChromosomeLength(LEN);
    pISCF->setMutationRate(MU);

    InfiniteSiteModel* pChrom1 
        = new IsmRec("one", pISCF, d1);
    InfiniteSiteModel* pChrom2
        = new IsmRec("one", pISCF, d2);


    unsigned int mismatch = countMismatch(pChrom1, pChrom2);
    CPPUNIT_ASSERT(mismatch == 1);
    mismatch = countMismatch(pChrom1, pChrom2);
    CPPUNIT_ASSERT(mismatch == 1);

    delete pChrom1; delete pChrom2;
}


/* 共通のsegregation siteを1個と、異なるsiteを1個持つ
   2つのInfiniteSiteModelオブジェクトに対するテスト */
void
InfiniteSiteModelTest::
test_countMismatch4(void)
{

    const double LEN = 20.0;
    const double MU  = 0.1;
    set<double> d1, d2;
    d1.insert(10.0);
    d1.insert(1.0);
    d2.insert(10.0);

    IsmRecFactory* pISCF = new IsmRecFactory;
    pISCF->setChromosomeLength(LEN);
    pISCF->setMutationRate(MU);

    InfiniteSiteModel* pChrom1 
        = new IsmRec("one", pISCF, d1);
    InfiniteSiteModel* pChrom2
        = new IsmRec("one", pISCF, d2);

    unsigned int mismatch = countMismatch(pChrom1, pChrom2);
    CPPUNIT_ASSERT(mismatch == 1);
    mismatch = countMismatch(pChrom2, pChrom1);
    CPPUNIT_ASSERT(mismatch == 1);

    delete pChrom1; delete pChrom2;
}



/* 共通のsegregation siteを1個と、異なるsiteを1個ずつ持つ
   2つのInfiniteSiteModelオブジェクトに対するテスト */
void
InfiniteSiteModelTest::
test_countMismatch5(void)
{
    const double LEN = 20.0;
    const double MU  = 0.1;
    set<double> d1, d2;
    d1.insert(10.0);
    d1.insert(1.0);
    d2.insert(10.0);
    d2.insert(15.0);

    IsmRecFactory* pISCF = new IsmRecFactory;
    pISCF->setChromosomeLength(LEN);
    pISCF->setMutationRate(MU);

    InfiniteSiteModel* pChrom1 
        = new IsmRec("one", pISCF, d1);
    InfiniteSiteModel* pChrom2
        = new IsmRec("one", pISCF, d2);

    unsigned int mismatch = countMismatch(pChrom1, pChrom2);
    //    cout << mismatch << flush;
    CPPUNIT_ASSERT(mismatch == 2);
    mismatch = countMismatch(pChrom1, pChrom2);
    CPPUNIT_ASSERT(mismatch == 2);

    delete pChrom1; delete pChrom2;
}




void
InfiniteSiteModelTest::
test_copy(void)
{
    double LENGTH= 20.0;
    double MU    = 0.5;

    IsmRecFactory* pF = new IsmRecFactory();
    pF->setChromosomeLength(LENGTH);
    pF->setMutationRate(MU);
    
    GeneticElement* pGE1 = pF->getInstance("a chromosome");
    GeneticElement* pGE2 = 0;

    InfiniteSiteModel* pChrom1 = dynamic_cast<InfiniteSiteModel*>(pGE1);
    pChrom1->mutate();
    pGE2 = pChrom1->copy(); // deep copy.
    InfiniteSiteModel* pChrom2 = dynamic_cast<InfiniteSiteModel*>(pGE2);
    unsigned int mismatch = countMismatch(pChrom1, pChrom2);    

    //    cout << mismatch << flush;
    CPPUNIT_ASSERT(mismatch == 0);

    delete pChrom1; pChrom1 = 0; pGE1=0;
    delete pChrom2; pChrom2 = 0; pGE2=0;
}


void
InfiniteSiteModelTest::
test_mutation(void)
{

    double LENGTH= 20.0;
    double MU    = 0.5;
    double REP   = 1000;

    IsmRecFactory* pF = new IsmRecFactory();
    pF->setChromosomeLength(LENGTH);
    pF->setMutationRate(MU);
    
    GeneticElement* pGE1 = pF->getInstance("a chromosome");
    GeneticElement* pGE2 = pF->getInstance("control");
    InfiniteSiteModel* pChrom1 = dynamic_cast<InfiniteSiteModel*>(pGE1);
    InfiniteSiteModel* pChrom2 = dynamic_cast<InfiniteSiteModel*>(pGE2);
    double mismatch = 0.0;

    for (size_type i=0; i<REP; i++) {
        pChrom1->mutate();
        mismatch += countMismatch(pChrom1, pChrom2);

        delete pChrom1;
        pChrom1 = dynamic_cast<InfiniteSiteModel*>( pF->getInstance("a chromosome") );
    }
    
    //  cout << mismatch/REP << flush;
    CPPUNIT_ASSERT(UTILS::nearly_eq(mismatch/REP, MU*LENGTH, 0.2));

    delete pChrom1; pChrom1 = 0; pGE1=0;
    delete pChrom2; pChrom2 = 0; pGE2=0;
}

void
InfiniteSiteModelTest::
test_recombination(void)
{
    set_seed(getpid());

    double LENGTH= 30.0;
    double MU1   = 0.2;
    double MU2   = 0.2;
    double REP   = 1000;

    set<double> s1, s2, sites;
    s1.insert(0.1);
    s2.insert(20.1);

    IsmRecFactory* pF1 = new IsmRecFactory();
    pF1->setChromosomeLength(LENGTH);
    pF1->setMutationRate(0);

    IsmRecFactory* pF2 = new IsmRecFactory();
    pF2->setChromosomeLength(LENGTH);
    pF2->setMutationRate(0);
    
    GeneticElement* pGE1 = pF1->getInstance("one");
    GeneticElement* pGE2 = pF2->getInstance("another");
    GeneticElement* pGE3 = 0;
    InfiniteSiteModel* pChrom1 = dynamic_cast<InfiniteSiteModel*>(pGE1);
    InfiniteSiteModel* pChrom2 = dynamic_cast<InfiniteSiteModel*>(pGE2);    
    InfiniteSiteModel* pChrom3 = 0;
    pChrom1->setSites(s1);
    pChrom2->setSites(s2);

//     cout << pChrom1->asXML() << endl;
//     cout << pChrom2->asXML() << endl;

    double count = 0.0;
    for (size_type i=0; i<REP; i++) {

        //PRINT_DEBUG=true;
        pGE3 = pChrom1->recombinate(pChrom2);
        //PRINT_DEBUG=false;
        pChrom3 = dynamic_cast<InfiniteSiteModel*>(pGE3);
        //cout << pChrom3->asXML() << endl;

        sites = pChrom3->getSites();

        if (sites.size() == 2 || sites.size() == 0)
            count++;

        delete pChrom3; pChrom3 = 0;
    }

    //cout << count/REP << flush;
    CPPUNIT_ASSERT(UTILS::nearly_eq(count/REP, 0.2, 0.05));

    delete pChrom1; pChrom1 = 0; pGE1=0;
    delete pChrom2; pChrom2 = 0; pGE2=0;
}



