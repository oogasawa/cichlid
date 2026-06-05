/* 
 * Population.hpp :  
 * Time-stamp: <02/07/15 16:11:55 oogasawa> 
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

#ifndef CICHLID_Population_HPP
#define CICHLID_Population_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/AbstractPopulation.hpp>
#include <cichlid/simul/Organism.hpp>

namespace CIC {
    using namespace std;

    class OrganismFactory;

    /** 任意交配集団が階層的に集まって出来た集団を表すクラス。
     * 
     */
    class Population : public AbstractPopulation {

        vector<AbstractPopulation*>  elements_;
        string                       Name_;
        map<pair<index_type, index_type>, double> migrationRates_;

    public:

        /*******************************
           constructors and destructors.
         *******************************/
        /// Default constructor.
        Population::
        Population(void) {}
        
        
        Population::
        Population(const vector<AbstractPopulation*>& pops, const string& name="") {
            elements_ = pops;
            Name_       = name;
        }

        
        /// Copy constructor.
        Population(const Population& rhs) {
            for (size_type i=0; i<rhs.size(); i++) {
                elements_.push_back( rhs.elements_[i]->copy() ); // deep copy.
            }
        }
        
        /// Destructor.
        virtual ~Population(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~Population ";
#endif
            for (size_type i=0; i<nSubPopulations(); i++) {
                delete elements_[i];
                elements_[i]=0;
            }
        }
        
        /// Assignment operator.
        Population& operator=(const Population& rhs);

        virtual void                clear(void);

        virtual AbstractPopulation* copy(void);

        /*******************************
           set, get and add methods.
         *******************************/       
        void                  addSubPopulation(AbstractPopulation* pPop);

        virtual string        getName(void) const { return Name_; }

        AbstractPopulation*   getSubPopulation(index_type ind) const;

        size_type             nSubPopulations(void) const;

        virtual void          setName(const string& name) { Name_ = name; }

        void                  setMigrationRates(const Array2D<double>& matrix);

        virtual size_type     size(void) const;


        /*******************************
              other const methods.
         *******************************/       
        virtual string              asXML(unsigned int indent=0) const;    
        virtual AbstractPopulation* breed(void) const;

        /*******************************
                other methods.
         *******************************/          



        virtual void                migrate(void);
        virtual void                mutate(void);
        virtual void                      immigrate(const vector<Organism*>&);
        virtual vector<Organism*>         emigrate(unsigned int);
        

    };
    
}

#endif
