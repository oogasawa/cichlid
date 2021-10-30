CXXFLAGS=-g -gstabs+ 
INCLUDES=-I$(top_srcdir) -I$(includedir)

bin_PROGRAMS=mendel ASP1


mendel_SOURCES=mendel.cpp
mendel_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la \
$(top_srcdir)/cichlid/simul/libcichlid.la



ASP1_SOURCES=ASP1.cpp
ASP1_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la \
$(top_srcdir)/cichlid/simul/libcichlid.la

