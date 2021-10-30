/* 
 * AbstractPopulation.hpp :  
 * Time-stamp: <02/07/15 16:07:13 oogasawa> 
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

#ifndef CICHLID_AbstractPopulation_HPP
#define CICHLID_AbstractPopulation_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>

namespace CIC {
    using namespace std;
    
    class Organism;

    /** PopulationおよびDemeクラスに対する基底(プロキシ)クラス。
     *  集団構造は階層的になり得る。この階層を表現するために
     *  compositeデザインパターンを使う。
     *  そのために純粋仮想クラス(プロキシ)が必要となる。
     */
    class AbstractPopulation {

    public:

        /********************************************
           constructor, destructor and copy methods. 
        *********************************************/
        
        /// Destructor.
        virtual ~AbstractPopulation(void) {
#ifndef RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~AbstractPopulation ";
#endif
        }
        
        virtual void                      clear(void)=0;
        virtual AbstractPopulation*       copy(void)=0;

        /********************************************
                  set- ,get- and add- methods. 
        *********************************************/

        virtual string                     getName(void) const=0;
        virtual AbstractPopulation*        getSubPopulation(size_type) const= 0;
        virtual size_type                  size(void) const=0;
        virtual void                       setName(const string& name)=0;

        /********************************************
                     other const methods.                   
        *********************************************/

        virtual string                    asXML(unsigned int indent=0) const=0;
        virtual AbstractPopulation*       breed(void) const=0;
        virtual size_type                 nSubPopulations(void) const =0;

        /********************************************
                        other methods.
        *********************************************/

        /// Make next generation of population size n.
        virtual void                      migrate(void)=0;
        virtual void                      mutate(void)=0;
        virtual void                      immigrate(const vector<Organism*>&)=0;
        virtual vector<Organism*>         emigrate(unsigned int)=0;


    };
    
}

#endif
