/* 
 * Gene.cpp : 
 * Time-stamp: <02/07/15 17:32:37 oogasawa> 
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

#include <algorithm>
#include <cichlid/utils/random.hpp>
#include <cichlid/utils/utils.hpp>
#include <cichlid/simul/Gene.hpp>


namespace CIC {


    string
    Gene::
    asXML(unsigned int indent) const
    {

        string xml;
    
        xml = UTILS::indent(indent);
        xml += "<gene name=\"";
        xml += getName();
        xml += "\">\n";
        xml += UTILS::indent(indent+INDENT_WIDTH);
        xml += "<allele index=\"";
        xml += UTILS::toString(getAllele());
        xml += "\" />\n";
        xml += UTILS::indent(indent);
        xml += "</gene>";

        return xml;
    }


    string
    Gene::
    asXML(const vector<index_type>& excludes, 
          unsigned int indent) const
    {
        string xml;

        if ( find(excludes.begin(), excludes.end(), getIndex()) != excludes.end() )
            xml  = this->asXML(indent);

        return xml;
    }


    GeneticElement*
    Gene::
    recombinate(GeneticElement* pGE) const
    {
        if ( UTILS::rand_N(2) == 0 )
            return this->copy(); // deep copy.
        else
            return pGE->copy();  // deep copy.
    }



}
