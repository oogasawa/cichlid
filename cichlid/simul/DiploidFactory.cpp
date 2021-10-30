/* 
 * DiploidFactory.cpp : A factory class for HigherOrganism objects.
 * Time-stamp: <02/07/23 19:48:01 oogasawa> 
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


#include <cichlid/simul/DiploidFactory.hpp>
#include <cichlid/simul/SimpleOrganism.hpp>
#include <cichlid/simul/GeneticElementFactory.hpp>
#include <cichlid/simul/Identifiers.hpp>
#include <cichlid/simul/HigherOrganism.hpp>
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {   

    /** Diploidオブジェクトを生成する。
     */
    Organism*
    DiploidFactory::
    getInstance(const string& id)
    {

        if ( nLinkageGroups() == 0) {
            RecoverableException err(Exception::RUNTIME, 
                                 __FILE__, __LINE__);
            err.addMessage("nucleus has not been allocated yet.");
            throw err;
        }


        HigherOrganism* pHO = new HigherOrganism(id);
        for (size_type i=0; i<nLinkageGroups(); i++) { 
            pHO->addGeneticElement(MATERNAL, i, 
                                   maternalNuclei_[i]->getInstance(elemNames_[i]));
            pHO->addGeneticElement(PATERNAL, i, 
                                   paternalNuclei_[i]->getInstance(elemNames_[i]));
        }

        return pHO;
    }


    void
    DiploidFactory::
    addGeneticElementFactory(GeneticElementFactory* pGEF, const string& geName, int origin)
    {
        elemNames_.push_back(geName);
        
        if ( origin == PATERNAL )
            paternalNuclei_.push_back(pGEF); // shallow copy.
        else if (origin == MATERNAL )
            maternalNuclei_.push_back(pGEF); // shallow copy.
        else if (origin == BOTH ) {
            paternalNuclei_.push_back(pGEF); // shallow copy.
            maternalNuclei_.push_back(pGEF); // shallow copy.
        }
        else  {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, 
                                            __FILE__, __LINE__);
            err.setMessage("Invalid origin specified.");
            err.addStatus("origin", UTILS::toString(origin));
            throw err;
        }
    }


    string
    DiploidFactory::
    asXML(unsigned int indent) const
    {
        string xml;
        xml = UTILS::indent(indent);
        xml += "<organism-parameters>\n";

        for (size_type i=0; i<nLinkageGroups(); i++) { 
            xml += maternalNuclei_[i]->asXML( indent+INDENT_WIDTH );
            xml += "\n";
        }

        for (size_type i=0; i<nLinkageGroups(); i++) {
            xml += paternalNuclei_[i]->asXML( indent+INDENT_WIDTH );
            xml += "\n";
        }
        xml += UTILS::indent(indent);
        xml += "</organism-parameters>";

        return xml;   
    }

    /**
     * 連鎖群の数をかえす。
     * 
     * @pre 父親由来の連鎖群の数と母親由来の連鎖群の数は等しくなければならない。
     */
    size_type
    DiploidFactory::
    nLinkageGroups(void) const
    {
        return paternalNuclei_.size();
    }

}
