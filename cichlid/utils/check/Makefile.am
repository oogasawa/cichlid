

## compile test program.
CXXFLAGS=-g -gstabs+ 
INCLUDES=-I$(top_srcdir) -I../../../ -I$(includedir) 
check_PROGRAMS=AllTest
AllTest_LDADD=-lgcc -lm -lgsl -lgslcblas -lstdc++  -lcppunit \
$(top_srcdir)/cichlid/utils/libcicutils.la

AllTest_SOURCES=AllTest.cpp \
 NumericalTest.hpp  NumericalTest.cpp \
 RandomTest.hpp     RandomTest.cpp \
 StatisticsTest.hpp StatisticsTest.cpp \
 UtilsTest.hpp UtilsTest.cpp

TESTS=$(check_PROGRAMS)




