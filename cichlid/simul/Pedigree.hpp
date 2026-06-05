/* 
 * Pedigree.hpp :  
 * Time-stamp: <02/07/15 19:40:44 oogasawa> 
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

#ifndef CICHLID_Pedigree_HPP
#define CICHLID_Pedigree_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/Organism.hpp>
#include <cichlid/simul/Phenotype.hpp>

namespace CIC {
    using namespace std;

    class PedigreeFactory;


    /** 家系図を表すクラス。
     * 
     */
    class Pedigree {

        string                    Name_;
        map<string, Organism*>    members_; // 家系メンバのNameとデータの組を保持する。
        const PedigreeFactory*    pFactory_;

        vector<Phenotype*>   phenotypes_;

    public:

        /*******************************
           constructors and destructors.
         *******************************/
        
        /// Destructor.
        virtual ~Pedigree(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~Pedigree ";
#endif
        }
        
        /// Assignment operator.
        Pedigree& operator=(const Pedigree& rhs);

        virtual void      clear(void);

        virtual Pedigree* copy(void);

        /*******************************
           set, get and add methods.
         *******************************/  

        /// このメンバ関数はPedigreeFactoryクラスからのみ呼ばれることが想定されている。
        /// pOrgはshallow copyされる。
        void                  addMember(Organism* pOrg); 

        Organism*             getMember(const string& name) const;

        Organism*             getFather(const string& name) const;

        Organism*             getMother(const string& name) const;

        virtual string        getName(void) const { return Name_; }

        vector<string>        getMemberNames(void) const;

        vector<string>        getNonFoundersNames(void) const;

        vector<string>        getFoundersNames(void) const;

        const Phenotype*      getPhenotype(const string& phName) const;

        virtual void          setName(const string& name) { Name_ = name; }

        void                  setFactory(const PedigreeFactory* pF);

        void                  addPhenotype(Phenotype* pPh);

        virtual size_type     size(void) const { return members_.size();}


        /*******************************
              other const methods.
         *******************************/       
        virtual string        asXML(unsigned int indent=0) const;

        size_type             nMembers(void) const { return members_.size(); }

        size_type             nFounders(void) const;

        size_type             nNonFounders(void) const;
    
        /*******************************
                other methods.
         *******************************/   

        void simulateNonFounder(void);
    };
    
}

#endif
