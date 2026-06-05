/* 
 * AbstractPopulationFactory.hpp :  
 * Time-stamp: <02/07/15 15:27:13 oogasawa> 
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

#ifndef CICHLID_AbstractPopulationFactory_HPP
#define CICHLID_AbstractPopulationFactory_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>

namespace CIC {
    using namespace std;

    class OrganismFactory;
    class Organism;

    /** 任意交配集団(class Deme)、および任意交配集団の階層構造からなる集団(class Population)
     *  に関するfactoryクラス。
     */
    class AbstractPopulationFactory {

    protected:
        /// The assignmen operation is inhibited.
        AbstractPopulationFactory& operator=(const AbstractPopulationFactory& rhs);
        
    public:
        
        /// Destructor.
        virtual ~AbstractPopulationFactory(void) {
#ifndef RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~AbstractPopulationFactory ";
#endif
        }
        
        virtual size_type           size(void) const = 0;

        virtual AbstractPopulation* getInstance(const string& id)=0;

        virtual string              asXML(unsigned int indent=0) const=0;    
    };
    
}

#endif
