#include <iostream>
#include "InfiniteAlleleGeneTest.hpp"
#include <cichlid/cichlid.hpp>


using namespace CIC;

void
InfiniteAlleleGeneTest::
test_getNewIndex(void)
{

    //    cout << "!" << flush;
    InfiniteAlleleIndexes an_obj;
    an_obj.addGene(0);
    CPPUNIT_ASSERT(an_obj.getNewIndex(0) == 1);
    CPPUNIT_ASSERT(an_obj.getNewIndex(0) == 2);

    an_obj.addGene(1);
    CPPUNIT_ASSERT(an_obj.getNewIndex(1) == 1);
    CPPUNIT_ASSERT(an_obj.getNewIndex(1) == 2);
    CPPUNIT_ASSERT(an_obj.getNewIndex(1) == 3);
    CPPUNIT_ASSERT(an_obj.getNewIndex(0) == 3);

}

void
InfiniteAlleleGeneTest::
test_getNewIndex2(void)
{

    const double MU=0.1;
    const unsigned int REP=100;
    unsigned int success;
    index_type   gIdx = theElementNames().addName("test_getNewIndex2");

    unsigned int c1=0;
    unsigned int c2=0;
    for (int i=0; i<REP; i++) {
        success = UTILS::rand_Bernoulli(MU);
        if (success != 0) {
            c1++;
            c2 = theInfiniteAlleleIndexes().getNewIndex(gIdx);
            //            cout << "(" << c1 << ", " << c2 << ")" << endl;
            CPPUNIT_ASSERT(c1 == c2);
        }
    }

}


/* InfiniteAlleleGeneFactoryを使って
   １個のオブジェクトを作成、破棄する。*/
void
InfiniteAlleleGeneTest::
test_InfiniteAlleleGene_factory1(void)
{
    InfiniteAlleleGeneFactory* pIAGF = new InfiniteAlleleGeneFactory;
    pIAGF->addAllele(1, 1.0);
     GeneticElement* pIAG = pIAGF->getInstance("a_const_gene");
    CPPUNIT_ASSERT(pIAG->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<InfiniteAlleleGene*>(pIAG)->getAllele() == 1);
     delete pIAG; pIAG=0;
}

/* InfiniteAlleleGeneFactoryにより
   全く同じ2個のオブジェクトを作成、破棄する。*/
void
InfiniteAlleleGeneTest::
test_InfiniteAlleleGene_factory2a(void)
{
    InfiniteAlleleGeneFactory* pGF = new InfiniteAlleleGeneFactory;
    pGF->addAllele(0, 1.0);
    GeneticElement* pInfiniteAlleleGene1 = pGF->getInstance("a_const_gene");
    GeneticElement* pInfiniteAlleleGene2 = pGF->getInstance("a_const_gene");
    CPPUNIT_ASSERT(pInfiniteAlleleGene1->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<InfiniteAlleleGene*>(pInfiniteAlleleGene1)->getAllele() == 0);
    CPPUNIT_ASSERT(pInfiniteAlleleGene2->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<InfiniteAlleleGene*>(pInfiniteAlleleGene2)->getAllele() == 0);
    delete pInfiniteAlleleGene1; pInfiniteAlleleGene1=0;
    CPPUNIT_ASSERT(pInfiniteAlleleGene2->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<InfiniteAlleleGene*>(pInfiniteAlleleGene2)->getAllele() == 0);
    delete pInfiniteAlleleGene2; pInfiniteAlleleGene2=0;
}


/* InfiniteAlleleGeneFactoryにより
   異なる2個のオブジェクトを作成、破棄する。*/
void
InfiniteAlleleGeneTest::
test_InfiniteAlleleGene_factory2b(void)
{
    InfiniteAlleleGeneFactory* pGF = new InfiniteAlleleGeneFactory;
    pGF->addAllele(1, 1.0);
    GeneticElement* pInfiniteAlleleGene1 = pGF->getInstance("a_const_gene");
    delete pGF; pGF=0;

    pGF = new InfiniteAlleleGeneFactory;
    pGF->addAllele(2, 1.0);
    GeneticElement* pInfiniteAlleleGene2 = pGF->getInstance("a_const_gene");
    delete pGF; pGF=0;

    CPPUNIT_ASSERT(pInfiniteAlleleGene1->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<InfiniteAlleleGene*>(pInfiniteAlleleGene1)->getAllele() == 1);
    CPPUNIT_ASSERT(pInfiniteAlleleGene2->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<InfiniteAlleleGene*>(pInfiniteAlleleGene2)->getAllele() == 2);
    delete pInfiniteAlleleGene1; pInfiniteAlleleGene1=0;
    CPPUNIT_ASSERT(pInfiniteAlleleGene2->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<InfiniteAlleleGene*>(pInfiniteAlleleGene2)->getAllele() == 2);
    delete pInfiniteAlleleGene2; pInfiniteAlleleGene2=0;

}


/* 対立遺伝子頻度が指定された通りの頻度で生成されているかのテスト
 */
void
InfiniteAlleleGeneTest::
test_AlleleFreqs(void)
{
     InfiniteAlleleGeneFactory* pGF = new InfiniteAlleleGeneFactory;

     pGF->addAllele(1, 0.5);
     pGF->addAllele(2, 0.5);

     GeneticElement *pGE1, *pGE2;
     InfiniteAlleleGene           *pInfiniteAlleleGene1, *pInfiniteAlleleGene2;

     int sum = 0;
     int total = 10000;
     for (int i=0; i<total; i++) {

         pGE1 = pGF->getInstance("loc1");
         pGE2 = pGF->getInstance("loc2");

         pInfiniteAlleleGene1 = dynamic_cast<InfiniteAlleleGene*>(pGE1);
         pInfiniteAlleleGene2 = dynamic_cast<InfiniteAlleleGene*>(pGE2);

         if (pInfiniteAlleleGene1->getAllele() == 1 && 
             pInfiniteAlleleGene2->getAllele() == 1)
             sum++;

         delete pGE1;
         delete pGE2;
     } 

     delete pGF;

     //     cout << (double)sum/total;
     CPPUNIT_ASSERT(UTILS::nearly_eq(0.25, (double)sum/total, 0.01));            


}


/* 指定した通りの突然変異率で突然変異がおこっているかどうかのテスト。 */
void
InfiniteAlleleGeneTest::
test_Mutation(void)
{
    const double MU = 0.1;
    InfiniteAlleleGeneFactory* pGF = new InfiniteAlleleGeneFactory;
    pGF->addAllele(0, 1.0);
    pGF->setMutationRate(MU);

    GeneticElement* pIAG = pGF->getInstance("a_const_gene");
    CPPUNIT_ASSERT(pIAG->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<InfiniteAlleleGene*>(pIAG)->getAllele() == 0);

    const unsigned int REPS = 100;
    index_type idx1, idx2=0;
    double  count = 0.0;
    for (unsigned int i=0; i<REPS; i++) {
        //        UTILS::PRINT_DEBUG=true;
        pIAG->mutate();
        UTILS::PRINT_DEBUG=false;
        idx1 = dynamic_cast<InfiniteAlleleGene*>(pIAG)->getAllele();
        //        cout << idx1 << " ";
        if (idx1 != idx2) {
            count++;
            idx2 = idx1;
        }
    }

    //    cout << count/REPS << flush;
    CPPUNIT_ASSERT(nearly_eq(count/REPS, MU, 0.05));

    delete pIAG; pIAG=0;    

}
