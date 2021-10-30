CXXFLAGS=-g -gstabs+ 
INCLUDES=-I$(top_srcdir) -I$(includedir)

bin_PROGRAMS=ISM_seg0 ISM_seg1 IAM_Fst0

# infinite site model without recombination.
ISM_seg0_SOURCES=ISM_seg0.cpp
ISM_seg0_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la \
$(top_srcdir)/cichlid/simul/libcichlid.la

# infinite site model with recombination.
ISM_seg1_SOURCES=ISM_seg1.cpp
ISM_seg1_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la \
$(top_srcdir)/cichlid/simul/libcichlid.la

# infinite allele model, for Write's F statistics
IAM_Fst0_SOURCES=IAM_Fst0.cpp
IAM_Fst0_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la \
$(top_srcdir)/cichlid/simul/libcichlid.la
