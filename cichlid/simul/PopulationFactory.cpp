/* 
 * PopulationFactory.cpp : 
 * Time-stamp: <02/07/15 16:12:44 oogasawa> 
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
#include <cichlid/simul/Organism.hpp>
#include <cichlid/simul/OrganismFactory.hpp>
#include <cichlid/simul/Population.hpp>
#include <cichlid/simul/PopulationFactory.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {

    AbstractPopulation*
    PopulationFactory::
    getInstance(const string& id)
    {

#ifndef CICHLID_RELEASE
        PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("nSubPopulations()", toString(nSubPopulations()));
        dbg.addStatus("factories_.size()", toString(factories_.size()));
        dbg.print();
#endif

        Population* pPop = new Population();
        AbstractPopulation *pA = 0;
        for (size_type i=0; i<nSubPopulations(); i++) {

#ifndef CICHLID_RELEASE
            dbg.reset(__FILE__, __LINE__);
            dbg.addStatus("nSubPopulations()", toString(nSubPopulations()));
            dbg.addStatus("factories_.size()", toString(factories_.size()));
            dbg.addStatus("i", toString( i ));
            dbg.print();
#endif

            pA = factories_[i]->getInstance(toString(i));
            
#ifndef CICHLID_RELEASE
            dbg.reset(__FILE__, __LINE__);
            dbg.addStatus("pA->getName()", toString(pA->getName()));
            dbg.addStatus("pA->size()", toString(pA->size()));
            dbg.addStatus("pPop->size()", toString(pPop->size()));
            dbg.print();
#endif
            pPop->addSubPopulation(pA);

#ifndef CICHLID_RELEASE
            dbg.reset(__FILE__, __LINE__);
            dbg.addStatus("pA->getName()", toString(pA->getName()));
            dbg.addStatus("pA->size()", toString(pA->size()));
            dbg.addStatus("pPop->size()", toString(pPop->size()));
            dbg.print();
#endif
        }

         pPop->setName(id);
         pPop->setMigrationRates(migrationRates_);

#ifndef CICHLID_RELEASE
            dbg.reset(__FILE__, __LINE__);
            dbg.addStatus("pPop->getName()", toString(pPop->getName()));
            dbg.addStatus("pPop->size()", toString(pPop->size()));
            dbg.print();
#endif
        return pPop;
    }


    string
    PopulationFactory::
    asXML(unsigned int indent) const
    {

        string xml;

        xml = UTILS::indent(indent);
        xml += "<population-parameters size=\"";
        xml += size();
        xml += "\">\n";
        for (size_type i=0; i<nSubPopulations(); i++) {
            xml += factories_[i]->asXML(indent+INDENT_WIDTH);
            xml += "\n";
        }
        xml += UTILS::indent(indent);
        xml += "</population-parameters>";

        return xml;
    }


    
    void
    PopulationFactory::
    setMigrationRates(const Array2D<double>& matrix)
    {
        if (matrix.nRows() > nSubPopulations() ||
            matrix.nColumns() > nSubPopulations() ) {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT,
                                            __FILE__, __LINE__);
            string msg = "The number of elements of migration rate matrix";
            msg += " is larger than the number of demes.";

            err.addMessage(msg);
            err.addStatus("matrix.nRows()", UTILS::toString(matrix.nRows()));
            err.addStatus("matrix.nColumns()", UTILS::toString(matrix.nColumns()));
            err.addStatus("nSubPopulations()", UTILS::toString(nSubPopulations()));
            throw err;
        }

        migrationRates_ = matrix;
    }

}
