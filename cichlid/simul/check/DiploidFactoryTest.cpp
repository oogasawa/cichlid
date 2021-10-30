

//#include <getopt.h>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <cichlid/cichlid.hpp>
#include "DiploidFactoryTest.hpp"

using namespace std;
using namespace CIC;
using namespace UTILS;

GeneticElementFactory*
define_chromosomes(const vector<double>& allele_freqs);
//Organism* 
//fertilize(const string& id, Organism* pMother, Organism* pFather);

void
DiploidFactoryTest::
test_it(void) 
{    

    // Set parameters.
    vector<double> allele_freqs(4);
    allele_freqs[0] = 0.210; allele_freqs[1] = 0.790;
    allele_freqs[2] = 0.210; allele_freqs[3] = 0.790;
    const unsigned int PEDIGREE = 10000;
    UTILS::set_seed(0);


    try {
            
        // Define chromosomes.
        GeneticElementFactory* pGEF = define_chromosomes(allele_freqs);


        // Set the chromosome definition to an OrganismFactory object.
        CIC::DiploidFactory*  pIF  = new DiploidFactory;
        pIF->addGeneticElementFactory(pGEF, BOTH); // shallow copy.
        pIF->addGeneticElementFactory(pGEF, BOTH); // shallow copy.
        pIF->addGeneticElementFactory(pGEF, BOTH); // shallow copy.
        pIF->addGeneticElementFactory(pGEF, BOTH); // shallow copy.
        pIF->addLinkageGroupID("Chrom1");
        pIF->addLinkageGroupID("Chrom2");
        pIF->addLinkageGroupID("Chrom3");
        pIF->addLinkageGroupID("Chrom4");


        CPPUNIT_ASSERT(pIF->nLinkageGroups()==4);
        
        // Simulate CEPH pedigrees.
        //UTILS::REPORT_STATUS=true;
        Organism* pGM1=pIF->getInstance("grand_mother1");
        CPPUNIT_ASSERT(pGM1->nLinkageGroups()==4);
        CPPUNIT_ASSERT(pGM1->getNuclearPhase()==2);
        //UTILS::REPORT_STATUS=false;
        
        Organism* pGF1=pIF->getInstance("grand_father1");
        Organism* pGM2=pIF->getInstance("grand_mother2");
        Organism* pGF2=pIF->getInstance("grand_father2");

        //        UTILS::PRINT_DEBUG=false;
        
        Organism* pMother=0;
        Organism* pFather=0;
        
        Organism* pSon1=0;
        Organism* pSon2=0;    
        Organism* pSon3=0;
        Organism* pSon4=0;    
        Organism* pSon5=0;
        Organism* pSon6=0;    
        Organism* pSon7=0;
        Organism* pSon8=0;    
        
//         for (CIC::size_type i=0; i<PEDIGREE; i++) {
            
//             // Fertilization.
//             pMother = CIC::fertilize("mother", pGM1, pGF1);
//             pFather = CIC::fertilize("father", pGM2, pGF2);
            
//             pSon1   = CIC::fertilize("son1", pMother, pFather);
//             pSon2   = CIC::fertilize("son2", pMother, pFather);
//             pSon3   = CIC::fertilize("son3", pMother, pFather);
//             pSon4   = CIC::fertilize("son4", pMother, pFather);
//             pSon5   = CIC::fertilize("son5", pMother, pFather);
//             pSon6   = CIC::fertilize("son6", pMother, pFather);
//             pSon7   = CIC::fertilize("son7", pMother, pFather);
//             pSon8   = CIC::fertilize("son8", pMother, pFather);    
            
//             // print genotype.
// //             cout << "<pedigree ID=\"" << UTILS::toString(i) << "\">\n";
// //             cout << pGM1->asXML()    << "\n";
// //             cout << pGF1->asXML()    << "\n";
// //             cout << pMother->asXML() << "\n";
// //             cout << pGM2->asXML()    << "\n";
// //             cout << pGM2->asXML()    << "\n";
// //             cout << pFather->asXML() << "\n";
// //             cout << pSon1->asXML()   << "\n";
// //             cout << pSon2->asXML()   << "\n";
// //             cout << pSon3->asXML()   << "\n";
// //             cout << pSon4->asXML()   << "\n";
// //             cout << pSon5->asXML()   << "\n";
// //             cout << pSon6->asXML()   << "\n";
// //             cout << pSon7->asXML()   << "\n";
// //             cout << pSon8->asXML()   << "\n";
// //             cout << "</pedigree>\n\n";
            
//             // Reinitialize founders.
//             pGM1->recast();
//             pGF1->recast();
//             pGM2->recast();
//             pGF2->recast();
            
//             delete pFather; delete pMother;
//             delete pSon1; delete pSon2; delete pSon3; delete pSon4;
//             delete pSon5; delete pSon6; delete pSon7; delete pSon8;
//         }
        
        delete pGM1;
        delete pGM2;
        delete pGF1;
        delete pGF2;
        delete pGEF;

    }
    catch (UTILS::RecoverableException& err) {
        cerr << err.report(__FILE__, __LINE__, "main") << endl;
    }
    catch (...) {
        cerr << "Unexpected error" << endl;
    }

}


// This function defines a chromosome template.
GeneticElementFactory*
define_chromosomes(const vector<double>& allele_freqs)
{
    StableGeneFactory* pGF = new StableGeneFactory;
    pGF->addAllele("A1", 0.25);
    pGF->addAllele("A2", 0.25);
    pGF->addAllele("A3", 0.25);
    pGF->addAllele("A4", 0.25);

    ChromosomeFactory*      pCF = new ChromosomeFactory;
    string geneID;
    for (int i=0; i<34; i++) { // total 102cM
        geneID = "marker-" + UTILS::toString(i);
        pCF->addLocus(geneID, (double)i*3.0, pGF); // shallow copy.
    }

    // Set Agent loci.
    StableGeneFactory* pAGF1 = new StableGeneFactory;
    StableGeneFactory* pAGF2 = new StableGeneFactory;
    pAGF1->addAllele("disease", allele_freqs[0]);
    pAGF1->addAllele("normal", allele_freqs[1]);
    pCF->addLocus("trait-1", 51.0, pAGF1); // shallow copy.

    pAGF2->addAllele("disease", allele_freqs[2]);
    pAGF2->addAllele("normal", allele_freqs[3]);
    pCF->addLocus("trait-2", 70.0, pAGF2); // shallow copy.

    return pCF;
}


