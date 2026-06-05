/* 
 * DemeFactory.hpp :  
 * Time-stamp: <02/07/15 16:08:56 oogasawa> 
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

#ifndef CICHLID_DemeFactory_HPP
#define CICHLID_DemeFactory_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/AbstractPopulationFactory.hpp>
#include <cichlid/simul/OrganismFactory.hpp>
#include <cichlid/simul/Organism.hpp>

namespace CIC {
    using namespace std;

    /** 任意交配を行う集団(Deme)を表すオブジェクトを生成するためのFactoryクラス。
     *  
     */
    class DemeFactory : public AbstractPopulationFactory {

        OrganismFactory* pFactory_;
        size_type        demeSize_;

    protected:
        /// The assignmen operation is inhibited.
        DemeFactory& operator=(const DemeFactory& rhs);
        
    public:
        
        /// Default constructor.
        DemeFactory(void) : pFactory_(0), demeSize_(0) { }

        /// Copy constructor.
        DemeFactory(const DemeFactory& rhs) {
            pFactory_ = rhs.pFactory_; // shallow copy;
            demeSize_  = rhs.demeSize_;
        }
        
        /// Destructor.
        virtual ~DemeFactory(void) {
#ifndef RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~DemeFactory ";
#endif
            // do nothing. You should not deallocate Deme factory.
        }
        

        /// Returns the population size of the initial generation.
        size_type   getDemeSize(void) const 
        { 
            return demeSize_; 
        }

        size_type size(void) const 
        {
            return demeSize_;
        }

        void setOrganismFactory(OrganismFactory* pOF) 
        {
            pFactory_ = pOF; // shallow copy;
        }
        
        void setDemeSize(unsigned int n) {
            demeSize_ = n;
        }

        AbstractPopulation* getInstance(const string& name);

        virtual string           asXML(unsigned int indent=0) const;    
    };
    
}

#endif
