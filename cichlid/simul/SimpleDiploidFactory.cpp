/* 
 * SimpleDiploidFactory.cpp : A factory class for HigherOrganism objects.
 * Time-stamp: <02/07/15 15:43:44 oogasawa> 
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


#include <cichlid/simul/SimpleDiploidFactory.hpp>
#include <cichlid/simul/SimpleOrganism.hpp>
#include <cichlid/simul/GeneticElementFactory.hpp>
#include <cichlid/simul/Identifiers.hpp>
#include <cichlid/simul/SimpleOrganism.hpp>
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {   

    /** SimpleDiploidオブジェクトを生成する。
     */
    Organism*
    SimpleDiploidFactory::
    getInstance(const string& id)
    {

        if (maternalNucleus_ == 0 || paternalNucleus_ == 0) {
            RecoverableException err(Exception::RUNTIME, 
                                 __FILE__, __LINE__);
            err.addMessage("nucleus has not been allocated yet.");
            throw err;
        }


        SimpleOrganism* pHO = new SimpleOrganism(id, 
                                                 maternalNucleus_->getInstance(elemName_), 
                                                 paternalNucleus_->getInstance(elemName_));
        return pHO;
    }


    void
    SimpleDiploidFactory::
    addGeneticElementFactory(GeneticElementFactory* pGEF, const string& geName, int origin)
    {
        elemName_ = geName;
        
        if ( origin == PATERNAL )
            paternalNucleus_ = pGEF; // shallow copy.
        else if (origin == MATERNAL )
            maternalNucleus_ = pGEF; // shallow copy.
        else if (origin == BOTH ) {
            paternalNucleus_ = pGEF; // shallow copy.
            maternalNucleus_ = pGEF; // shallow copy.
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
    SimpleDiploidFactory::
    asXML(unsigned int indent) const
    {
        string xml;
        xml = UTILS::indent(indent);
        xml += "<organism-parameters>\n";

        xml += maternalNucleus_->asXML( indent+INDENT_WIDTH );
        xml += "\n";
        xml += paternalNucleus_->asXML( indent+INDENT_WIDTH );
        xml += "\n";
        xml += UTILS::indent(indent);
        xml += "</organism-parameters>\n";

        return xml;   
    }

    /**
     * 連鎖群の数をかえす。
     * 
     */
    size_type
    SimpleDiploidFactory::
    nLinkageGroups(void) const
    {
        if (paternalNucleus_ == 0 && maternalNucleus_ == 0)
            return 0;
        else
            return 1;
    }

}
