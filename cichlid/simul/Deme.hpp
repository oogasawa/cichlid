/* 
 * Deme.hpp :  
 * Time-stamp: <02/07/15 16:10:08 oogasawa> 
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

#ifndef CICHLID_Deme_HPP
#define CICHLID_Deme_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/AbstractPopulation.hpp>
#include <cichlid/simul/Organism.hpp>

namespace CIC {
    using namespace std;

    class OrganismFactory;

    /** 任意交配集団を表すクラス。
     * 
     */
    class Deme : public AbstractPopulation {

        string             demeName_;
        vector<Organism*>  elements_;
        size_type          demeSize_; // The deme size of the next generation.
        
    public:

        /********************************************
           constructor, destructor and copy methods. 
        *********************************************/

        
        /// Default constructor.
        Deme(void) : demeSize_(0) {}
        //        Deme(void) : pTemplate_(0), demeSize_(0) {}

        /// constructor.
        explicit Deme(size_type n) : demeSize_(n) {}


        /// Copy constructor.
        Deme(const Deme& rhs) {
            for (size_type i=0; i<rhs.size(); i++) {
                elements_.push_back( rhs.elements_[i]->copy() ); // deep copy.
            }
            demeName_   = rhs.demeName_;
            demeSize_ = rhs.demeSize_;
        }
        
        /// Destructor.
        virtual ~Deme(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~Deme ";
#endif
      
            for (size_type i=0; i<size(); i++) {
                delete elements_[i];
                elements_[i] = 0;
            }

        }
        
        /// Assignment operator.
        Deme& operator=(const Deme& rhs);

        virtual void        clear(void);
        virtual Deme*       copy(void);

        /********************************************
                  set- ,get- and add- methods. 
        *********************************************/

        void                addMember(Organism* pOrg);

        virtual string      getName(void) const { return demeName_; }
        Organism*           getMember(index_type ind) const;

        AbstractPopulation* getSubPopulation(size_type i) const { return const_cast<Deme*>(this); }

        /// Get the target number of members of this deme.
        /// After a migration step, the target number can be different from the actual number of members.
        size_type           getDemeSize(void) const { return demeSize_; }

        virtual void        setName(const string& name) { demeName_ = name; }

        /// Get the target number of members of this deme.
        /// After a migration step, the target number can be different from the actual number of members.
        void                setDemeSize(size_type n) { demeSize_ = n; }

        /// The actual number of members in 'this' deme now.
        virtual size_type   size(void) const { return elements_.size(); }


        /********************************************
                     other const methods.                   
        *********************************************/

        virtual string           asXML(unsigned int indent=0) const;    

        virtual size_type        nSubPopulations(void) const { return 0; }

       /********************************************
                        other methods.
        *********************************************/

        /// Make next generation of population size n.
        virtual AbstractPopulation*       breed(void) const;
        virtual void                      migrate(void) { } // do nothing.
        virtual void                      mutate(void);
        virtual void                      immigrate(const vector<Organism*>&);
        virtual vector<Organism*>         emigrate(unsigned int);
    };
    
}

#endif
