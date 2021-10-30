

## compile test program.
CXXFLAGS=-g -gstabs+ 

INCLUDES=-I$(top_srcdir) -I../../../ -I$(includedir) 

check_PROGRAMS=test_genetic_element test_organism test_population

test_genetic_element_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la\
$(top_srcdir)/cichlid/simul/libcichlid.la

test_genetic_element_SOURCES = test_genetic_element.cpp \
 ChromosomeTest.hpp ChromosomeTest.cpp \
 ChromosomeFactoryTest.hpp ChromosomeFactoryTest.cpp \
 GeneTest.hpp       GeneTest.cpp \
 IdentifiersTest.hpp IdentifiersTest.cpp \
 InfiniteAlleleGeneTest.hpp InfiniteAlleleGeneTest.cpp \
 InfiniteSiteModelTest.hpp  InfiniteSiteModelTest.cpp

test_organism_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la\
$(top_srcdir)/cichlid/simul/libcichlid.la

test_organism_SOURCES = test_organism.cpp \
 SimpleOrganismTest.hpp       SimpleOrganismTest.cpp

test_population_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la\
$(top_srcdir)/cichlid/simul/libcichlid.la

test_population_SOURCES = test_population.cpp \
 DemeTest.hpp       DemeTest.cpp \
 PopulationTest.hpp PopulationTest.cpp \
 PedigreeTest.hpp   PedigreeTest.cpp \
 PhenotypeTest.hpp  PhenotypeTest.cpp



TESTS=$(check_PROGRAMS)




