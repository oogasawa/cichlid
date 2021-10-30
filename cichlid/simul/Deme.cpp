/* 
 * Deme.cpp : 
 * Time-stamp: <02/07/16 11:29:02 oogasawa> 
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
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/random.hpp>
#include <cichlid/utils/utils.hpp>
#include <cichlid/utils/PrintDebug.hpp>
#include <cichlid/simul/Organism.hpp>
#include <cichlid/simul/OrganismFactory.hpp>
#include <cichlid/simul/Deme.hpp>
#include <cichlid/simul/DemeFactory.hpp>

namespace CIC {
    using namespace std;
    using namespace UTILS;

    /*
    Deme::
    Deme(size_type n, OrganismFactory* pFac)
    {
        pTemplate_ = pFac; // shallow copy;
        demeSize_  = n;
        Organism* pOrg = 0;
        for (size_type i=0; i<n; i++) {
            pOrg = pTemplate_->getInstance(toString(i));
            elements_.push_back(pOrg); // shallow copy.
        }
    }
    */

    /*
    Deme& 
    Deme::
    operator=(const Deme& rhs)
    {
        if (this != &rhs) {

            // clear this object.
            for (size_type i=0; i<getDemeSize(); i++) {
            
            }

            // ...
        }

        return *this;
    }
    */

    void
    Deme::
    clear(void)
    {
        for (size_type i=0; i<size(); i++) {
            delete elements_[i];
            elements_[i] = 0;
        }
        
        elements_.clear();
        demeName_ = "";
    }

    Deme*
    Deme::
    copy(void)
    {
        Deme* pDeme = new Deme();
        pDeme->elements_.resize(size());
        for (size_type i=0; i<size(); i++) 
            pDeme->elements_[i] =  elements_[i]->copy();

        pDeme->demeName_ = demeName_;
        pDeme->demeSize_  = demeSize_;

        return pDeme;
    }

    AbstractPopulation*
    Deme::
    breed(void) const
    {
        Deme* pDeme = new Deme(0);
        pDeme->setDemeSize(getDemeSize());
        Organism*   pChild = 0;
        size_type org1, org2;

        Organism* pEgg;
        Organism* pSperm;

        UTILS::PrintDebug dbg(__FILE__, __LINE__);

        // getDemeSize() returns the target number of next generation members.
        // size() return the actual number of this deme.
        for (size_type i=0; i<getDemeSize(); i++) { 
            org1 = UTILS::rand_N(size());
            org2 = UTILS::rand_N(size());

#ifndef RELEASE
            dbg.reset(__FILE__, __LINE__);
            dbg.addMessage("  ... in Deme::breed() method.");
            dbg.addStatus("(target) size of the deme", toString(getDemeSize()));
            dbg.addStatus("actual size of the deme", toString(size()));
            dbg.addStatus("index of the mother", toString(org1));
            dbg.addStatus("index of the father", toString(org2));            
            dbg.print();
#endif        

            pEgg = elements_[org1]->meiosis();
            pSperm = elements_[org2]->meiosis();

            pChild = pEgg->copulate(pSperm, toString(i));
            pDeme->addMember(pChild); // shallow copy;

            delete pEgg;
            delete pSperm;
            pEgg = pSperm = 0;
        }


#ifndef RELEASE
        dbg.reset(__FILE__, __LINE__);
        dbg.addMessage("  ... in Deme::breed() method. next generation.");
        dbg.addStatus("(target) size of the deme", toString(pDeme->getDemeSize()));
        dbg.addStatus("actual size of the deme", toString(pDeme->size()));
        dbg.print();
#endif        


        return pDeme; // shallow copy.
    }

    vector<Organism*>
    Deme::
    emigrate(size_type n)
    {
        if (n>size()) {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, 
                                            __FILE__, __LINE__);
            err.addMessage("The number of emigrants is larger than the deme size.");
            err.addStatus("the number of emigrants", UTILS::toString(n));
            err.addStatus("deme size", UTILS::toString(size()));
            throw err;
        }

        vector<index_type> idxs = UTILS::choose(size(), n);

#ifndef RELEASE
        UTILS::PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("idxs", toString(idxs, " "));
        dbg.print();
#endif 
        
        vector<Organism*>  ret;
        for (size_type i=n; i>0; i--) {
            ret.push_back(elements_[idxs[i-1]]); // shallow copy.
            elements_.erase(elements_.begin()+idxs[i-1]);
        }

#ifndef RELEASE
        dbg.reset(__FILE__, __LINE__);
        dbg.addMessage("  ... in the Deme::emigrate() method.");
        dbg.addStatus("number of emigrants", toString(ret.size()));
        for (size_type i=0; i<ret.size(); i++)
            dbg.addStatus("Name of emigrants", ret[i]->getName());
        dbg.print();
#endif 

        return ret;
    }

    
    void
    Deme::
    immigrate(const vector<Organism*>& orgs)
    {
        elements_.insert(elements_.end(), orgs.begin(), orgs.end());
    }


    void
    Deme::
    addMember(Organism* pOrg)
    {
#ifndef RELEASE
        PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("actual size of this deme", UTILS::toString(size()));
        //        dbg.addStatus("Deme", asXML());
        dbg.print();
#endif
        elements_.push_back(pOrg); // shallow copy.

#ifndef RELEASE
        dbg.reset(__FILE__, __LINE__);
        dbg.addStatus("actual size of this deme", UTILS::toString(size()));
        //        dbg.addStatus("Deme", asXML());
        dbg.print();
#endif

    }


    Organism*
    Deme::
    getMember(index_type ind) const
    {
        if (ind >= size()) {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, 
                                            __FILE__, __LINE__);
            err.addStatus("ind", UTILS::toString(ind));
            throw err;
        }

        return elements_[ind];
    }

    string
    Deme::
    asXML(unsigned int indent) const
    {
        
        string xml;
        xml = UTILS::indent(indent);
        xml += "<deme name=\"";
        xml += getName();
        xml += "\">\n";

#ifndef RELEASE
        UTILS::PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("size()", toString(size()));
        dbg.print();
#endif  RELEASE

        xml += UTILS::indent(indent+INDENT_WIDTH);
        xml += "<genotype>\n";
        for (size_type i=0; i<size(); i++) {

            xml += getMember(i)->asXML(indent+INDENT_WIDTH*2);
            xml += "\n";
        }
        xml += UTILS::indent(indent+INDENT_WIDTH);
        xml += "</genotype>\n";
  
        xml += UTILS::indent(indent);
        xml += "</deme>";

        return xml;
    }


    void
    Deme::
    mutate(void)
    {
        for (size_type i=0; i<elements_.size(); i++) {
            elements_[i]->mutate();
        }
        
    }

}
