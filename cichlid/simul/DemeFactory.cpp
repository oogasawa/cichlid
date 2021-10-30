/* 
 * DemeFactory.cpp : 
 * Time-stamp: <02/07/15 16:09:47 oogasawa> 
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
#include <string>
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/PrintDebug.hpp>
#include <cichlid/simul/Organism.hpp>
#include <cichlid/simul/OrganismFactory.hpp>
#include <cichlid/simul/Deme.hpp>
#include <cichlid/simul/DemeFactory.hpp>

namespace CIC {

    AbstractPopulation*
    DemeFactory::
    getInstance(const string& name)
    {

        if (pFactory_ == 0) {
            RecoverableException err(Exception::RUNTIME, 
                                     __FILE__, __LINE__);
            err.addMessage("Any object of the OrganismFactory derived classes has not been set yet.");
            throw err;
        }

        Deme* pPop = new Deme();
#ifndef RELEASE
        PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("Deme Size", UTILS::toString(getDemeSize()));
        dbg.addStatus("size()", UTILS::toString(size()));
        dbg.print();
#endif

        Organism* pO = 0;
        for (size_type i=0; i<getDemeSize(); i++) {
            pO = pFactory_->getInstance(toString(i));
            pPop->addMember(pO);
        }

#ifndef RELEASE
        dbg.reset(__FILE__, __LINE__);
        dbg.addStatus("Deme Size", UTILS::toString(getDemeSize()));
        dbg.addStatus("size()", UTILS::toString(size()));
        dbg.print();
#endif

        pPop->setName(name);
        pPop->setDemeSize( getDemeSize() );
        return pPop;
    }


    string
    DemeFactory::
    asXML(unsigned int indent) const
    {

        string xml;

        xml = UTILS::indent(indent);
        xml += "<deme-parameters size=\"";
        xml += UTILS::toString( size() );
        xml += "\">\n";
        xml += pFactory_->asXML(indent+INDENT_WIDTH);
        xml += "\n";
        xml += UTILS::indent(indent);
        xml += "</deme-parameters>";

        return xml;
    }


}
