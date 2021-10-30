/* 
 * GeneFactoryImpl.cpp : 
 * Time-stamp: <02/05/20 17:15:27 oogasawa> 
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
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/random.hpp>
#include <cichlid/simul/Gene.hpp>
#include <cichlid/simul/GeneFactoryImpl.hpp>
#include <cichlid/simul/Identifiers.hpp>
#include <cichlid/simul/ObjectIndex.hpp>
#include <cichlid/simul/StableGene.hpp>

namespace CIC {

    /**********************
    private methods 
    ***********************/
    void
    GeneFactoryImpl::
    _addAllele(const string& id, double freq)
    {
        spAlleleIDs_->addID(id);
        spAlleleFreqs_->addFreq(freq);
    }

    /**********************
    public methods 
    ***********************/

    string
    GeneFactoryImpl::
    getAlleleID(index_type idx)
    {
        return spAlleleIDs_->getID(idx);
    }

    double
    GeneFactoryImpl::
    getAlleleFreq(index_type idx)
    {
        return spAlleleFreqs_->getFreq(idx);
    }

    Gene*
    GeneFactoryImpl::
    getInstance(const string& geneID)
    {

        vector<double> freqs = getAlleleFreqs();
        Gene* pInstance      = new StableGene(theElementIDs().addID(geneID), 
                                              UTILS::pick_up(freqs), 
                                              theObjectIndexes().getNewIndex(), this);
        return pInstance;
    }


    void
    GeneFactoryImpl::
    recast(StableGene* pG)
    {
        vector<double> freqs = getAlleleFreqs();
        pG->_setAlleleIndex( UTILS::pick_up(freqs) );
    }

    void
    GeneFactoryImpl::
    reportStatus(unsigned int indent=0) const {
        if (REPORT_STATUS == true) {
            cerr << UTILS::indent(indent) 
                 << "<class name=\"GeneFactoryImpl\">" << endl;

            // refCount_
            cerr << UTILS::indent(indent+INDENT_WIDTH)
                 << "<private-member name=\"refCount_\" value=\"" << refCount_ << "\" />" << endl;

            // shareable_
            cerr << UTILS::indent(indent+INDENT_WIDTH)
                 << "<private-member name=\"shareable_\" value=\"" << shareable_ << "\" />" << endl;

            // spAlleleIDs_
            cerr << UTILS::indent(indent+INDENT_WIDTH)
                 << "<private-member name=\"spAlleleIDs_\" >" << endl;
            spAlleleIDs_->reportStatus(indent+INDENT_WIDTH*2);
            cerr << endl;
            cerr << UTILS::indent(indent+INDENT_WIDTH)
                 << "</private-member>" << endl;

            // spAlleleFreqs_
            cerr << UTILS::indent(indent+INDENT_WIDTH)
                 << "<private-member name=\"spAlleleFreqs_\" >" << endl;
            spAlleleFreqs_->reportStatus(indent+INDENT_WIDTH*2);
            cerr << endl;
            cerr << UTILS::indent(indent+INDENT_WIDTH)
                 << "</private-member>" << endl;

            cerr << UTILS::indent(indent) 
                 << "</class>" << endl;    
        }
    }

}
