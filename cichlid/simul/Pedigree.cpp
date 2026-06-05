/* 
 * Pedigree.cpp :  
 * Time-stamp: <02/07/16 11:26:04 oogasawa> 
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


#include <cichlid/simul/Pedigree.hpp>
#include <cichlid/simul/PedigreeFactory.hpp>
#include <cichlid/simul/Phenotype.hpp>
#include <cichlid/utils/utils.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {

    using namespace std;
    using namespace UTILS;

    /// Assignment operator.
    Pedigree& 
    Pedigree::
    operator=(const Pedigree& rhs) 
    {
        if ( this != &rhs ) {

            clear();

            Name_       = rhs.Name_;
            pFactory_ = rhs.pFactory_;
            
            map<string, Organism*>::const_iterator itr;
            for (itr = rhs.members_.begin(); itr != rhs.members_.end(); itr++)
                members_[itr->first] = itr->second->copy(); // deep copy.
        }
        else
            return *this;
    }


    void
    Pedigree::
    clear(void)
    {
        Name_ = "";
        pFactory_ = 0; // factoryに関してはメモリの回収は行わない。

        map<string, Organism*>::iterator itr;
        for (itr = members_.begin(); itr != members_.end(); itr++)
            delete itr->second;

        members_.clear();
    }

    Pedigree*
    Pedigree::
    copy(void)
    {
        Pedigree* pRet = new Pedigree;
        *pRet = *this;
        
        return pRet;
    }

    vector<string>
    Pedigree::
    getNonFoundersNames(void) const 
    { 
        return pFactory_->getNonFoundersNames(); 
    }
    
    vector<string>
    Pedigree::
    getFoundersNames(void) const 
    { 
        return pFactory_->getFoundersNames(); 
    }
    
    
    void
    Pedigree::
    setFactory(const PedigreeFactory* pF) 
    { 
        pFactory_ = pF; 
    }
    
    size_type
    Pedigree::
    nFounders(void) const 
    { 
        return pFactory_->nFounders(); 
    }
    
    size_type
    Pedigree::
    nNonFounders(void) const 
    { 
        return pFactory_->nNonFounders();
    }
    

    /**
     * pOrgはshallow copyされる。
     */
    void
    Pedigree::
    addMember(Organism* pOrg)
    {
        string name = pOrg->getName();
        members_[name] = pOrg; // shallow copy.
    }


    const Phenotype*
    Pedigree::
    getPhenotype(const string& phName) const
    {
        vector<Phenotype*>::const_iterator itr;
        for (itr = phenotypes_.begin(); itr != phenotypes_.end(); itr++) {
            if ( (*itr)->getName() == phName )
                return *itr;
        }
    }

    void
    Pedigree::
    addPhenotype(Phenotype* pPh)
    {
        phenotypes_.push_back(pPh);
    }


    /** nameで表されるNameを持つ家系メンバの実体を返す。
     *  nameが空文字列、または家系中にnameで表されるメンバが存在しない場合には
     *  ヌルポインタが返される。
     */
    Organism*
    Pedigree::
    getMember(const string& name) const
    {
        map<string, Organism*>::const_iterator itr;
        itr = members_.find(name);
        if ( itr == members_.end() ) 
            return 0;
        else
            return itr->second;

    }


    Organism*
    Pedigree::
    getFather(const string& name) const
    {
        string father = pFactory_->getFathersName(name);
        return getMember(father);
    }



    Organism*
    Pedigree::
    getMother(const string& name) const
    {
        string mother = pFactory_->getMothersName(name);
        return getMember(mother);
    }

    void
    Pedigree::
    simulateNonFounder(void)
    {
        vector<string> nfs          = getNonFoundersNames();
        unsigned int   undetermined = nNonFounders();

        Organism* pF=0;
        Organism* pM=0;
        Organism* pEgg=0;
        Organism* pSperm=0;
        Organism* pChild=0;

        while (undetermined > 0) {
            for (size_type i=0; i<nfs.size(); i++) {

                // the member has already allocated.
                if (getMember(nfs[i]) != 0)
                    continue;

                pF = getFather(nfs[i]);
                pM = getMother(nfs[i]);

#ifndef CICHLID_RELEASE
                PrintDebug dbg(__FILE__, __LINE__);
                dbg.addStatus("father's name", pF->getName());
                dbg.addStatus("mother's name", pM->getName());
                dbg.addStatus("member name", UTILS::toString(nfs[i]));
                dbg.addStatus("nfs", UTILS::toString(nfs, " "));
                dbg.print();
#endif

                if (pF != 0 && pM != 0) { // father and mother are allocated.
                    pEgg = pM->meiosis();
                    pSperm = pF->meiosis();
                    pChild = pEgg->copulate(pSperm); // make new object.
                    pChild->setName( nfs[i] );
                    members_[nfs[i]] = pChild;       // shallow copy.
                    
                    undetermined--;
                }
            }
        }

    }

    vector<string>
    Pedigree::
    getMemberNames(void) const
    {
        vector<string> ids;
        map<string, Organism*>::const_iterator itr;
        for (itr = members_.begin(); itr != members_.end(); itr++) 
            ids.push_back(itr->first);

        return ids;
    }


    string
    Pedigree::
    asXML(unsigned int indent) const
    {
        string xml;
        vector<string> ids = getMemberNames();

        xml  = UTILS::indent(indent);
        xml += "<pedigree name=\"";
        xml += getName();
        xml += "\" >\n";

        
        xml += pFactory_->printRelation(indent+INDENT_WIDTH);
        xml += "\n";

        for (size_type i=0; i<phenotypes_.size(); i++) {
            xml += phenotypes_[i]->asXML(indent+INDENT_WIDTH);
            xml += "\n";
        }

        xml += UTILS::indent(indent+INDENT_WIDTH);
        xml += "<genotype>\n";
        for (size_type i=0; i<ids.size(); i++) {
            xml += getMember(ids[i])->asXML(indent+INDENT_WIDTH*2);
            xml += "\n";
        }
        xml += UTILS::indent(indent+INDENT_WIDTH);
        xml += "</genotype>\n";
        
        xml += UTILS::indent(indent);
        xml += "</pedigree>\n";        

        return xml;
    }






}
