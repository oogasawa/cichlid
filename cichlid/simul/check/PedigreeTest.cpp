#include <iostream>
#include "PedigreeTest.hpp"

#include <cichlid/cichlid.hpp>

namespace CIC {

    /* 1個体からなるPedigreeオブジェクトを生成する。*/
    void
    PedigreeTest::
    test_factory1a(void)
    {
        StableGeneFactory* pSGF = new StableGeneFactory;
        pSGF->addAllele(0, 0.5);
        pSGF->addAllele(1, 0.5);
        
        SimpleDiploidFactory* pSDF = new SimpleDiploidFactory;
        pSDF->addGeneticElementFactory(pSGF, "gene", BOTH);

        PedigreeFactory* pPF = new PedigreeFactory;
        pPF->addMember("a member", pSDF);

        Pedigree* pPed = pPF->getInstance("test");
        //        cout << pPed->asXML() << endl;

        delete pSGF;
        delete pSDF;
        delete pPF;
        delete pPed;

    }

    /* 1個体からなるPedigreeオブジェクトを生成する。*/
    void
    PedigreeTest::
    test_factory1b(void)
    {
        StableGeneFactory* pSGF = new StableGeneFactory;
        pSGF->addAllele(0, 0.5);
        pSGF->addAllele(1, 0.5);

        ChromosomeFactory* pCF = new ChromosomeFactory;
        pCF->addLocus(pSGF, "loc1", 0.0);
        pCF->addLocus(pSGF, "loc2", 10.0);
        
        SimpleDiploidFactory* pSDF = new SimpleDiploidFactory;
        pSDF->addGeneticElementFactory(pCF, "chrom1", BOTH);

        PedigreeFactory* pPF = new PedigreeFactory;
        pPF->addMember("a member", pSDF);

        Pedigree* pPed = pPF->getInstance("test");
        //        cout << pPed->asXML() << endl;

        delete pSGF;
        delete pCF;
        delete pSDF;
        delete pPF;
        delete pPed;

    }

    /* 1個体からなるPedigreeオブジェクトを生成する。*/
    void
    PedigreeTest::
    test_factorySPa(void)
    {
        StableGeneFactory* pSGF = new StableGeneFactory;
        pSGF->addAllele(0, 0.5);
        pSGF->addAllele(1, 0.5);
        
        SimpleDiploidFactory* pSDF = new SimpleDiploidFactory;
        pSDF->addGeneticElementFactory(pSGF, "gene", BOTH);

        PedigreeFactory* pPF = new PedigreeFactory;
        pPF->addMember("father", pSDF);
        pPF->addMember("mother", pSDF);
        pPF->addMember("son1", "father", "mother");
        pPF->addMember("son2", "father", "mother");

         Pedigree* pPed = pPF->getInstance("test");
        //        cout << pPed->asXML() << endl;

        delete pSGF;
        delete pSDF;
        delete pPF;
        delete pPed;
    }


    void 
    PedigreeTest::
    test_factorySPb(void)
    {
        const double SPACE=2.0;
        const double POS  =3.5;
        const int    MARKER=10;
        const int    REP   = 3;
        try {
            // set simulation conditions.
//             StableGeneFactory *pSF = new StableGeneFactory;
//             pSF->addAllele(0, 0.1);
//             pSF->addAllele(1, 0.9);

            StableGeneFactory *pMarker = new StableGeneFactory;
            pMarker->addAllele(0, 0.5);
            pMarker->addAllele(1, 0.5);
        
            ChromosomeFactory* pChrom = new ChromosomeFactory;
            for (CIC::size_type i=0; i<MARKER; i++)
                pChrom->addLocus(pMarker, "MK-"+UTILS::toString(i), i*SPACE);        
//             pChrom->addLocus(pSF, "T", POS);

//            cout << pChrom->asXML() << endl;

            SimpleDiploidFactory* pDF = new SimpleDiploidFactory;
            pDF->addGeneticElementFactory(pChrom, "ch1", BOTH);

            //            cout << pDF->asXML() << endl;


            PedigreeFactory* pPF = new PedigreeFactory;
            pPF->addMember("mother", pDF);
            pPF->addMember("father", pDF);
            pPF->addMember("son1", "father", "mother");
            pPF->addMember("son2", "father", "mother");

            //            cout << pPF->asXML() << endl;

            // simulation.

            PRINT_DEBUG=true;

            size_type i=0;
            Pedigree* pPed = 0;
            pPed = pPF->getInstance(UTILS::toString(i));
            //            cout << pPed->asXML() << endl;
           
            
        }
        catch (UTILS::RecoverableException& err) {
            cerr << err.report(__FILE__, __LINE__, "main") << endl;
            exit(1);
        }
    }


}

