
#include <cichlid/cichlid.hpp>
#include "ChromosomeFactoryTest.hpp"


void
ChromosomeFactoryTest::
test_addLocusPos(void)
{
    CIC::ChromosomeFactory* pCFI = new CIC::ChromosomeFactory;

    CPPUNIT_ASSERT( pCFI->_addLocusPos(0.0) == 0 );
    CPPUNIT_ASSERT( pCFI->_addLocusPos(0.1) == 1 );
    CPPUNIT_ASSERT( pCFI->_addLocusPos(0.2) == 2 );
    CPPUNIT_ASSERT( pCFI->_addLocusPos(-10) == 0 ); 
    
    delete pCFI;
}
