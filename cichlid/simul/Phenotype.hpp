/* 
 * Phenotype.hpp :  
 * Time-stamp: <02/07/16 10:37:23 oogasawa> 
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

#ifndef CICHLID_Phenotype_HPP
#define CICHLID_Phenotype_HPP

#include <map>
#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/Organism.hpp>

namespace CIC {
    using namespace std;

    /** Phenotype情報を保持するクラス。
     *  Pedigreeオブジェクトごと、Populationオブジェクトごとに、
     *  このクラスのオブジェクトを持つ。
     */
    class Phenotype {

        string                 phName_;
        map<Organism*, string> phValues_;

    public:

        /*******************************
           constructors and destructors.
         *******************************/
        
        /// Destructor.
        virtual ~Phenotype(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~Phenotype ";
#endif
        }
        
        virtual void       clear(void) { phValues_.clear(); }

        /*******************************
           set, get and add methods.
         *******************************/  
        string getName(void) const { return phName_; }

        string getValue(Organism* const pOrg) const;
        
        void   setName(const string& phn) { phName_ = phn; }
        
        void   setValue(Organism* const pOrg, const string& phv);

        /*******************************
              other const methods.
         *******************************/       

        string  asXML(index_type indent=0) const;
    
        /*******************************
                other methods.
         *******************************/   


    };
    
}

#endif
