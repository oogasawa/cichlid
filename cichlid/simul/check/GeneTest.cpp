#include <iostream>
#include "GeneTest.hpp"
#include <cichlid/cichlid.hpp>

using namespace CIC;

/* StableGeneのコンストラクタ／デストラクタを直接呼ぶことで、
   １個のオブジェクトを作成、破棄する。*/
void
GeneTest::
test_StableGene_constructor1(void)
{
  UTILS::theElementNames().clear();
    Gene* pGene = new StableGene("a gene", 1);

    CPPUNIT_ASSERT(pGene->getName() == "a gene");
    CPPUNIT_ASSERT(pGene->getAllele() == 1);
    CPPUNIT_ASSERT(theElementNames().size() == 1);
    delete pGene; pGene=0;
}

/* StableGeneのコンストラクタ／デストラクタを直接呼ぶことで、
   2個のオブジェクトを作成、破棄する。*/
void
GeneTest::
test_StableGene_constructor2a(void)
{
  theElementNames().clear();
    Gene* pGene1 = new StableGene("a gene", 1);
    Gene* pGene2 = new StableGene("a gene", 2);

    CPPUNIT_ASSERT(pGene1->getName() == "a gene");
    CPPUNIT_ASSERT(pGene1->getAllele() == 1);

    CPPUNIT_ASSERT(pGene2->getName() == "a gene");
    CPPUNIT_ASSERT(pGene2->getAllele() == 2);

    CPPUNIT_ASSERT(theElementNames().size() == 1);

    delete pGene1;
    delete pGene2;
}


/* StableGeneのコンストラクタ／デストラクタを直接呼ぶことで、
   Nameの異なる2個のオブジェクトを作成、破棄する。*/
void
GeneTest::
test_StableGene_constructor2b(void)
{
  theElementNames().clear();
    Gene* pGene1 = new StableGene("a gene", 1);
    Gene* pGene2 = new StableGene("another gene", 2);

    CPPUNIT_ASSERT(pGene1->getName() == "a gene");
    CPPUNIT_ASSERT(pGene1->getAllele() == 1);

    CPPUNIT_ASSERT(pGene2->getName() == "another gene");
    CPPUNIT_ASSERT(pGene2->getAllele() == 2);

    CPPUNIT_ASSERT(theElementNames().size() == 2);

    delete pGene1;
    delete pGene2;
}



/* copy()メソッドにより
   全く同じ2個のオブジェクトを作成、破棄する。*/
void
GeneTest::
test_StableGene_copy(void)
{

    Gene* pGene1 = new StableGene("a gene", 1);
    GeneticElement* pGene2 = pGene1->copy();

    CPPUNIT_ASSERT(pGene1->getName() == "a gene");
    CPPUNIT_ASSERT(pGene1->getAllele() == 1);
    CPPUNIT_ASSERT(dynamic_cast<Gene*>(pGene2)->getName() == "a gene");
    CPPUNIT_ASSERT(dynamic_cast<Gene*>(pGene2)->getAllele() == 1);
    delete pGene1; pGene1=0;
    delete pGene2; pGene2=0;

}


/* StableGeneFactoryを使って
   １個のオブジェクトを作成、破棄する。*/
void
GeneTest::
test_StableGene_factory1(void)
{
    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(0, 1.0);
    GeneticElement* pGene = pGF->getInstance("a_const_gene");
    CPPUNIT_ASSERT(pGene->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<Gene*>(pGene)->getAllele() == 0);
    delete pGene; pGene=0;
}

/* StableGeneFactoryにより
   全く同じ2個のオブジェクトを作成、破棄する。*/
void
GeneTest::
test_StableGene_factory2a(void)
{
    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(1, 1.0);
    GeneticElement* pGene1 = pGF->getInstance("a_const_gene");
    GeneticElement* pGene2 = pGF->getInstance("a_const_gene");
    CPPUNIT_ASSERT(pGene1->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<Gene*>(pGene1)->getAllele() == 1);
    CPPUNIT_ASSERT(pGene2->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<Gene*>(pGene2)->getAllele() == 1);
    delete pGene1; pGene1=0;
    CPPUNIT_ASSERT(pGene2->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<Gene*>(pGene2)->getAllele() == 1);
    delete pGene2; pGene2=0;
}


/* StableGeneFactoryにより
   異なる2個のオブジェクトを作成、破棄する。*/
void
GeneTest::
test_StableGene_factory2b(void)
{
    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele(1, 1.0);
    GeneticElement* pGene1 = pGF->getInstance("a_const_gene");
    delete pGF; pGF=0;

    pGF = new StableGeneFactory;
    pGF->addAllele(2, 1.0);
    GeneticElement* pGene2 = pGF->getInstance("a_const_gene");
    delete pGF; pGF=0;

    CPPUNIT_ASSERT(pGene1->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<Gene*>(pGene1)->getAllele() == 1);
    CPPUNIT_ASSERT(pGene2->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<Gene*>(pGene2)->getAllele() == 2);
    delete pGene1; pGene1=0;
    CPPUNIT_ASSERT(pGene2->getName() == "a_const_gene");
    CPPUNIT_ASSERT(dynamic_cast<Gene*>(pGene2)->getAllele() == 2);
    delete pGene2; pGene2=0;

}


/* 対立遺伝子頻度が指定された通りの頻度で生成されているかのテスト
 */
void
GeneTest::
test_AlleleFreqs(void)
{
     StableGeneFactory* pGF = new StableGeneFactory;

     pGF->addAllele(1, 0.5);
     pGF->addAllele(2, 0.5);

     GeneticElement *pGE1, *pGE2;
     Gene           *pGene1, *pGene2;

     int sum = 0;
     int total = 10000;
     for (int i=0; i<total; i++) {

         pGE1 = pGF->getInstance("loc1");
         pGE2 = pGF->getInstance("loc2");

         pGene1 = dynamic_cast<Gene*>(pGE1);
         pGene2 = dynamic_cast<Gene*>(pGE2);

         if (pGene1->getAllele() == 1 && 
             pGene2->getAllele() == 1)
             sum++;

         delete pGE1;
         delete pGE2;
     } 

     delete pGF;

     //     cout << (double)sum/total;
     CPPUNIT_ASSERT(UTILS::nearly_eq(0.25, (double)sum/total, 0.01));            


}

