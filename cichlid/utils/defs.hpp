/* 
 * defs.hpp : Declarations and definitions of common names and macros used by Cichlid.
 * Time-stamp: <2002/06/26 12:12:53 oogasawa> 
 * This file is part of the Cichlid program package. 
 *
 * Copyright (C) 2002 Osamu Ogasawara <oogasawa@ims.u-tokyo.ac.jp>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
*/


#ifndef CICHLID_DEFS_HPP
#define CICHLID_DEFS_HPP

#include <climits>
#include <iostream>
#include <string>
#include <vector>

// When you compile a release version, uncomment next line.
//#define CICHLID_RELEASE

// shorten the namespace identifier.
#define CIC       cichlid
#define UTILS     cichlid_utils
#define CIC_IMPL  cichlid_implement

// debug message output.
#define DEBUG_OUT cerr

namespace CIC {

  // definitions of types.
    typedef unsigned int            size_type;
    typedef unsigned int            index_type;
    typedef unsigned char           allele_type;
    typedef unsigned char           gender_type;
    typedef double                  age_type;
    
  
  // Pointers to genetic map functions.
  typedef double (*mapfunc)(double);
  
  
  // constants.
  const gender_type MALE    = 1;
  const gender_type FEMALE  = 0;
  const gender_type UNKNOWN = 2;
  const gender_type SIMULATE = 10;
  
  const gender_type PATERNAL = 1;
  const gender_type MATERNAL = 0;
  const gender_type BOTH     = 100;
  
  const index_type  INVALID = UINT_MAX;
  const unsigned int INDENT_WIDTH = 2; // Indent width of XML data.
} // The end of the namespace CIC.
  
namespace UTILS {

  typedef unsigned int            ErrorCodeType;
  
  // Flags for printing debug information.
  extern bool DEBUG_DESTRUCTOR;
  extern bool PRINT_DEBUG;
  

} // The end of the namespace UTILS

#endif

