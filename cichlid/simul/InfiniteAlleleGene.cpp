/* 
 * InfiniteAlleleGene.cpp : 
 * Time-stamp: <02/07/15 15:24:48 oogasawa> 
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

#include <cichlid/simul/InfiniteAlleleGene.hpp>
#include <cichlid/simul/Identifiers.hpp>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/random.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {
    using namespace std;

    InfiniteAlleleIndexes& theInfiniteAlleleIndexes(void)
    {
        static InfiniteAlleleIndexes THE_INFINITE_ALLELE_INDEXES;
        return THE_INFINITE_ALLELE_INDEXES;
    }



    GeneticElement*
    InfiniteAlleleGene::
    copy(void) const
    {
        InfiniteAlleleGene* pGene = new InfiniteAlleleGene(geneIndex_, alleleIndex_, mutationRate_);
        return pGene;
    }

    string
    InfiniteAlleleGene::
    asXML(unsigned int indent) const
    {

        string xml;
        xml = UTILS::indent(indent);
        xml += "<gene Name=\"";
        xml += getName();
        xml += "\" >\n";
        xml += UTILS::indent(indent+INDENT_WIDTH);
        xml += "<allele index=\"";
        xml += UTILS::toString(getAllele());
        xml += "\" />\n";
        xml += UTILS::indent(indent);
        xml += "</gene>";

        return xml;
    }


    string
    InfiniteAlleleGene::
    asXML(const vector<index_type>& excludes, 
          unsigned int indent) const
    {
        string xml;

        if ( find(excludes.begin(), excludes.end(), getIndex()) != excludes.end() )
            xml  = this->asXML(indent);

        return xml;
    }


    string
    InfiniteAlleleGene::
    getName(void) const
    { 
        return theElementNames().getName(geneIndex_);
    }


    void
    InfiniteAlleleGene::
    mutate(void)
    {
        unsigned int success = UTILS::rand_Bernoulli(mutationRate_);
        if (success) {
            alleleIndex_ = theInfiniteAlleleIndexes().getNewIndex(getIndex());
        }
#ifndef CICHLID_RELEASE
        UTILS::PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("gName", toString(getIndex()));
        dbg.addStatus("mu", toString(mutationRate_));
        dbg.addStatus("allele", toString(alleleIndex_));
        dbg.addStatus("success", toString(success));
        dbg.print();
#endif

    }

}
