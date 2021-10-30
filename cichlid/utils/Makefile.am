CXXFLAGS=-g -gstabs+ -w
INCLUDES=-I$(top_srcdir)

lib_LTLIBRARIES = libcicutils.la
libcicutils_la_SOURCES=exception.hpp exception.cpp \
 defs.hpp defs.cpp             \
 getopt.h getopt.c             \
 numerical.hpp numerical.cpp   \
 random.hpp random.cpp         \
 statistics.hpp statistics.cpp \
 utils.hpp utils.cpp           \
 Array2D.hpp                   \
 PrintDebug.hpp PrintDebug.cpp \
 RCObject.hpp RCObject.cpp     \
 RCPtr.hpp 

utils_includedir=$(includedir)/cichlid/utils
utils_include_HEADERS=  \
 exception.hpp          \
 defs.hpp               \
 getopt.h               \
 numerical.hpp          \
 random.hpp             \
 statistics.hpp         \
 utils.hpp              \
 Array2D.hpp            \
 PrintDebug.hpp         \
 RCObject.hpp           \
 RCPtr.hpp 

SUBDIRS=check



