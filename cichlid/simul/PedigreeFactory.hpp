/* 
 * PedigreeFactory.hpp :  
 * Time-stamp: <02/07/15 15:33:39 oogasawa> 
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

#ifndef CICHLID_PedigreeFactory_HPP
#define CICHLID_PedigreeFactory_HPP

#include <map>
#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/OrganismFactory.hpp>

namespace CIC {
    using namespace std;

    class PedigreeNode {
        string           father_;
        string           mother_;
        OrganismFactory* factory_;
        Organism*        pOrg_;
    public:
        PedigreeNode(void) : factory_(0), pOrg_(0) {}

        ~PedigreeNode(void)
        {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << "~PedigreeNode";
#endif
            delete pOrg_;
            pOrg_ = 0;
        }

        PedigreeNode& operator=(const PedigreeNode& rhs) {
            if (this != &rhs) {
                father_ = rhs.father_;
                mother_ = rhs.mother_;
                factory_ = rhs.factory_;
                
                delete pOrg_;
                pOrg_ = rhs.pOrg_->copy();
            }
            return *this;
        }

        
        string           getFathersName(void) const { return father_; }
        string           getMothersName(void) const { return mother_; }
        OrganismFactory* getFactory(void) const { return factory_; }
        Organism*        getOrganism(void) const { return pOrg_; }

        void setOrganism(Organism* pO) { pOrg_ = pO; }
        void setFactory(OrganismFactory* pF) { factory_ = pF; }
        void setParents(const string& f, const string& m) {
            father_ = f;
            mother_ = m;
        }

    };


    /** 家系(pedigree)に関するfactoryクラス
     * 
     */
    class PedigreeFactory { 

        map<string, PedigreeNode>       nodes_;
        
    protected:
        /// The assignment operation is inhibited.
        PedigreeFactory& operator=(const PedigreeFactory& rhs);
        
    public:
        /********************************************
           constructor, destructor and copy methods. 
        *********************************************/        

        /// Destructor.
        virtual ~PedigreeFactory(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~PedigreeFactory ";
#endif
        }

        /********************************************
                  set- ,get- and add- methods. 
        *********************************************/

        virtual Pedigree* getInstance(const string& id) const;

        vector<string> getFoundersNames(void) const;
        vector<string> getNonFoundersNames(void) const;
        
        string getFathersName(const string& name) const;

        string getMothersName(const string& name) const;

        /// Return the number of subpopulations.
        virtual size_type size(void) const {
            return nodes_.size();
        }

        /// Add an object of derived classes of AbstractPedigreeFactory.
        void addMember(const string& id, OrganismFactory* pOF) {
            nodes_[id].setFactory(pOF); // shallow copy;
        }

        /// Add an object of derived classes of AbstractPedigreeFactory.
        void addMember(const string& id, const string& father, const string& mother) {
            nodes_[id].setParents(father, mother);
        }


        /********************************************
                     other const methods.                   
        *********************************************/

        bool isFounder(const string& id) const {

            map<string, PedigreeNode>::const_iterator itr;
            itr = nodes_.find(id);

            if ( (itr->second).getFathersName() == "" && (itr->second).getMothersName() =="" )
                return true;
            else
                return false;
        }
                
        bool isNonFounder(const string& id) const {
            return !isFounder(id);
        }

        size_type nFounders(void) const;

        size_type nNonFounders(void) const;

        string printRelation(unsigned int indent=0) const;
        string printFounders(unsigned int indent=0) const;

        virtual string              asXML(unsigned int indent=0) const;    
    };
    
}

#endif
