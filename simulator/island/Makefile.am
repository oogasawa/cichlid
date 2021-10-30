CXXFLAGS=-g -gstabs+ 
INCLUDES=-I$(top_srcdir) -I$(includedir)

bin_PROGRAMS=IM_ISM_seg0

# infinite site model without recombination.
IM_ISM_seg0_SOURCES=IM_ISM_seg0.cpp
IM_ISM_seg0_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la \
$(top_srcdir)/cichlid/simul/libcichlid.la

