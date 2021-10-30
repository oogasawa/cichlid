CXXFLAGS=-g -gstabs+ 
INCLUDES=-I$(top_srcdir) -I$(includedir)

noinst_PROGRAMS=dist2rec chi2_pdf chi2_cdf


dist2rec_SOURCES=dist2rec.cpp
dist2rec_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la \
$(top_srcdir)/cichlid/simul/libcichlid.la



chi2_pdf_SOURCES=chi2_pdf.cpp
chi2_pdf_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la \
$(top_srcdir)/cichlid/simul/libcichlid.la  

chi2_cdf_SOURCES=chi2_cdf.cpp
chi2_cdf_LDADD=@LIBS@ \
$(top_srcdir)/cichlid/utils/libcicutils.la \
$(top_srcdir)/cichlid/simul/libcichlid.la  
