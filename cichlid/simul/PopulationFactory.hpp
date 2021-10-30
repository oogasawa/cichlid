/* 
 * PopulationFactory.hpp :  
 * Time-stamp: <2002/06/14 19:18:45 oogasawa> 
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

#ifndef CICHLID_PopulationFactory_HPP
#define CICHLID_PopulationFactory_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/AbstractPopulationFactory.hpp>

namespace CIC {
    using namespace std;

    class OrganismFactory;
    class Organism;

    /** 分集団の集合からなる集団(class Population)に関するfactoryクラス
     * 
     */
    class PopulationFactory : public AbstractPopulationFactory  { 

        vector<AbstractPopulationFactory*> factories_;
        Array2D<double>                    migrationRates_;

    protected:
        /// The assignment operation is inhibited.
        PopulationFactory& operator=(const PopulationFactory& rhs);
        
    public:
        /********************************************
           constructor, destructor and copy methods. 
        *********************************************/        

        /// Destructor.
        virtual ~PopulationFactory(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~PopulationFactory ";
#endif
        }

        /********************************************
                  set- ,get- and add- methods. 
        *********************************************/

        
        /// Return the number of subpopulations.
        virtual size_type size(void) const {
            return factories_.size();
        }

        /// Add an object of derived classes of AbstractPopulationFactory.
        void addPopulationFactory(AbstractPopulationFactory* pPF) {
            factories_.push_back(pPF); // shallow copy;
        }

        /// Return the number of subpopulations.
        size_type nSubPopulations(void) const { return factories_.size(); }
        
        virtual AbstractPopulation* getInstance(const string& id);

        void setMigrationRates(const Array2D<double>& matrix); 

        /********************************************
                     other const methods.                   
        *********************************************/

        virtual string              asXML(unsigned int indent=0) const;    
    };
    
}

#endif
