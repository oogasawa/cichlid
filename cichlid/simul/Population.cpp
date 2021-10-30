/* 
 * Population.cpp : 
 * Time-stamp: <02/07/16 11:22:49 oogasawa> 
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
#include <iostream>
#include <string>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/random.hpp>
#include <cichlid/utils/utils.hpp>
#include <cichlid/utils/PrintDebug.hpp>
#include <cichlid/simul/Organism.hpp>
#include <cichlid/simul/OrganismFactory.hpp>
#include <cichlid/simul/Population.hpp>
#include <cichlid/simul/PopulationFactory.hpp>

namespace CIC {
    using namespace std;
    using namespace UTILS;

    /*
    Population& 
    Population::
    operator=(const Population& rhs)
    {

        if (this != &rhs) {

            // clear this object.
            for (size_type i=0; i<getPopulationSize(); i++) {
            
            }

            // ...
        }

        return *this;
    }
    */

    void
    Population::
    clear(void)
    {
        for (size_type i=0; i<elements_.size(); i++) 
            delete elements_[i];
        elements_.clear();
        Name_ = "";
    }

    AbstractPopulation*
    Population::
    copy(void)
    {
        Population* pPop = new Population();
        pPop->elements_.resize(elements_.size());
        for (size_type i=0; i<elements_.size(); i++) 
            pPop->elements_[i] =  elements_[i]->copy(); // deep copy.

        pPop->Name_ = Name_;
    }

    AbstractPopulation*
    Population::
    breed(void) const
    {
        Population* pPop = new Population();
        for (size_type i=0; i<nSubPopulations(); i++) {
            pPop->addSubPopulation( getSubPopulation(i)->breed() );
        }
        return pPop; // shallow copy.
    }


    void
    Population::
    migrate(void) 
    {
        index_type   from, to;
        double       rate;
        unsigned int mig;
        vector<Organism*> emigrants;
        
        map<pair<index_type, index_type>, double>::const_iterator itr;
        UTILS::PrintDebug dbg(__FILE__, __LINE__);
        for (itr = migrationRates_.begin();
             itr != migrationRates_.end(); itr++) {
            from = itr->first.first;
            to   = itr->first.second;
            rate = itr->second;
            mig  = (unsigned int)floor(rate*getSubPopulation(from)->size());

#ifndef RELEASE
            dbg.reset(__FILE__, __LINE__);
            dbg.addStatus("from", UTILS::toString(from));
            dbg.addStatus("to", UTILS::toString(to));
            dbg.addStatus("rate", UTILS::toString(rate));
            dbg.addStatus("mig", UTILS::toString(mig));
            dbg.addStatus("size of 'from'", UTILS::toString(getSubPopulation(from)->size()));
            dbg.addStatus("size of 'to'", UTILS::toString(getSubPopulation(to)->size()));
            dbg.print();
#endif

            emigrants = getSubPopulation(from)->emigrate(mig);

#ifndef RELEASE
            dbg.reset(__FILE__, __LINE__);
            dbg.addStatus("emigrants.size()", toString(emigrants.size()));
            for (size_type i=0; i<emigrants.size(); i++)
                dbg.addStatus("emigrant:", emigrants[i]->getName());
            dbg.print();
#endif

            getSubPopulation(to)->immigrate(emigrants);

#ifndef RELEASE
            dbg.reset(__FILE__, __LINE__);
            dbg.addStatus("size of 'from'", toString(getSubPopulation(from)->size()));
            dbg.addStatus("size of 'to'", toString(getSubPopulation(to)->size()));
            dbg.print();
#endif

        }            
    }


    vector<Organism*>
    Population::
    emigrate(size_type n)
    {
        vector<Organism*> emigrants, tmp;

        if (n==0) 
            return emigrants;

        unsigned int picked;
        UTILS::PrintDebug dbg(__FILE__, __LINE__);
        for (size_type i=0; i<nSubPopulations()-1; i++) {
            picked = rand_N(n);
            tmp = getSubPopulation(i)->emigrate(picked); // shallow copy.

#ifndef RELEASE
            dbg.reset(__FILE__, __LINE__);
            for (size_type i=0; i<tmp.size(); i++)
                dbg.addStatus("emigrants(tmp)", tmp[i]->getName());
            dbg.print();
#endif
            emigrants.insert(emigrants.end(), tmp.begin(), tmp.end()); // shallow copy.
            n -= picked;
        }
        size_type i=nSubPopulations()-1;
        tmp = getSubPopulation(i)->emigrate(n); // shallow copy.
        emigrants.insert(emigrants.end(), tmp.begin(), tmp.end()); // shallow copy.

#ifndef RELEASE
            dbg.reset(__FILE__, __LINE__);
            for (size_type i=0; i<emigrants.size(); i++)
                dbg.addStatus("emigrants", emigrants[i]->getName());
            dbg.print();
#endif

        return emigrants;
    }


    void
    Population::
    immigrate(const vector<Organism*>& og)
    {
        
        vector<Organism*> tmp;
        vector<Organism*> orgs = og;
        random_shuffle(orgs.begin(), orgs.end());
        unsigned int n = orgs.size();
        unsigned int picked;
        for (size_type i=0; i<nSubPopulations()-1; i++) {
            tmp.clear();
            picked = rand_N(n);
            tmp.insert(tmp.begin(), orgs.begin(), orgs.begin()+picked);
            getSubPopulation(i)->immigrate(tmp); // shallow copy.
            n -= picked;
            orgs.erase(orgs.begin(), orgs.begin()+picked);
        }
        size_type i=nSubPopulations()-1;
        getSubPopulation(i)->immigrate(orgs); // shallow copy.
    }

    size_type
    Population::
    nSubPopulations(void) const 
    {
        return elements_.size();
    }

    size_type
    Population::
    size(void) const 
    {
        size_type total = 0;
        for (size_type i=0; i<nSubPopulations(); i++)
            total += elements_[i]->size();
     
        return total;
    }


    void
    Population::
    addSubPopulation(AbstractPopulation* pPop)
    {
#ifndef CICHLID_RELEASE
        PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("elements_.size()", toString(elements_.size()));
        dbg.print();
#endif
        elements_.push_back(pPop); // shallow copy.

#ifndef CICHLID_RELEASE
        dbg.reset(__FILE__, __LINE__);
        dbg.addStatus("elements_.size()", toString(elements_.size()));
        dbg.print();
#endif
    }


    AbstractPopulation*
    Population::
    getSubPopulation(index_type ind) const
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
    Population::
    asXML(unsigned int indent) const
    {

        string xml;
        try {
            xml = UTILS::indent(indent);
            xml += "<population name=\"";
            xml += getName();
            xml += "\">\n";

            for (size_type i=0; i<nSubPopulations(); i++) {
                xml += getSubPopulation(i)->asXML(indent+INDENT_WIDTH);
                xml += "\n";
            }
            xml += UTILS::indent(indent);
            xml += "</population>";
        }
        catch (UTILS::RecoverableException& err) {
            cerr << err.report(__FILE__, __LINE__, "Population::asXML") << endl;
            throw;
        }

        return xml;
    }



    void
    Population::
    setMigrationRates(const Array2D<double>& matrix)
    {
        migrationRates_.clear();
        pair<index_type, index_type> tmp(0,0);
        map<vector<index_type>, double>::const_iterator itr;
        for (itr = matrix.data_.begin(); itr != matrix.data_.end(); itr++) {
            tmp.first = itr->first[0];
            tmp.second = itr->first[1];
            migrationRates_[tmp] = itr->second;
        }
            
    }


    void
    Population::
    mutate(void)
    {
        for (size_type i=0; i<nSubPopulations(); i++) {
            getSubPopulation(i)->mutate();
        }
    }

}
