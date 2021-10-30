
/* 
 * GeneticElement.cpp : 
 * Time-stamp: <02/07/15 14:53:46 oogasawa> 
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

#include <iostream>
#include <cichlid/simul/GeneticElement.hpp>
#include <cichlid/simul/Identifiers.hpp>

ostream& 
operator<<(ostream& dest, const CIC::GeneticElement* const source)
{
    dest << source->asXML();
    return dest;
}

namespace CIC {

    string          
    GeneticElement::
    asXML(const vector<index_type>& excludes,
          unsigned int indent) const
    {

        for (size_type i=0; i<excludes.size(); i++)
            if ( excludes[i] == getIndex() )
                return "";

        return asXML();

    }

  string
  GeneticElement::
  getName(void) const
  {
    return theElementNames().getName(getIndex());
  }


    GeneticElement* 
    GeneticElement::
    searchGeneticElement(index_type elemIndex) const
    {
        if (elemIndex == getIndex())
            return const_cast<GeneticElement*>(this);
        else
            return 0;
    }

    GeneticElement* 
    GeneticElement::
    searchGeneticElement(const string& gName) const
    {
        return searchGeneticElement(theElementNames().getIndex(gName));
    }


} // the end of the namespace CIC.

namespace UTILS {

    string toString(const CIC::GeneticElement* pGE)
    {   
        return pGE->asXML();
    }  

}  // the end of the namespace CIC.
