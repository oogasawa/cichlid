/* 
 * Phenotype.cpp :  
 * Time-stamp: <02/07/16 12:06:38 oogasawa> 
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


#include <cichlid/simul/Organism.hpp>
#include <cichlid/simul/Phenotype.hpp>
#include <cichlid/utils/utils.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {

    using namespace std;
    using namespace UTILS;


    string 
    Phenotype::
    getValue(Organism* const pOrg) const
    {
        map<Organism*, string>::const_iterator itr;
        itr = phValues_.find(pOrg);
        if ( itr != phValues_.end() ) 
            return itr->second;
        else
            return "";
    }

    void
    Phenotype::
    setValue(Organism* const pOrg, const string& phv)
    {
        phValues_[pOrg] = phv;
    }

    string  
    Phenotype::
    asXML(index_type indent) const 
    {
        string xml;
        map<Organism*, string>::const_iterator itr;
        xml += UTILS::indent(indent);
        xml += "<phenotype name=\"";
        xml += getName();
        xml += "\" >\n";
        for (itr = phValues_.begin(); itr != phValues_.end(); itr++) {
            xml += UTILS::indent(indent+INDENT_WIDTH);
            xml += "<individual name=\"";
            xml += itr->first->getName();
            xml += "\" value=\"";
            xml += itr->second;
            xml += "\" />\n";
        }
        xml += UTILS::indent(indent);
        xml += "</phenotype>";

        return xml;
    }
    

}
