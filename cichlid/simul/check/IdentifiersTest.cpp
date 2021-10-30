
#include <vector>
#include "IdentifiersTest.hpp"
#include <cichlid/cichlid.hpp>

using namespace std;

void
IdentifiersTest::
test_it(void)
{
    vector<CIC::index_type> index(3);

    CIC::theElementNames().clear();

    index[0] = CIC::theElementNames().addName("a");
    index[1] = CIC::theElementNames().addName("b");
    index[2] = CIC::theElementNames().addName("c");

    CPPUNIT_ASSERT(CIC::theElementNames().size()==3);    
    CPPUNIT_ASSERT(CIC::theElementNames().getIndex("a") 
                   == CIC::theElementNames().addName("a"));
    CPPUNIT_ASSERT(CIC::theElementNames().getName(index[0]) == "a");
    CPPUNIT_ASSERT(CIC::theElementNames().getName(index[1]) == "b");
    CPPUNIT_ASSERT(CIC::theElementNames().getName(index[2]) == "c");
}
