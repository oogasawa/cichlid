/* 
 * Organism.hpp : Abstract class of organism classes.
 * Time-stamp: <02/07/15 17:20:43 oogasawa> 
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

#ifndef CICHLID_HigherOrganism_HPP
#define CICHLID_HigherOrganism_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/Array2D.hpp>
#include <cichlid/simul/GeneticElement.hpp>
#include <cichlid/simul/Organism.hpp>
#include <cichlid/simul/SimpleOrganism.hpp>

namespace CIC {

    using namespace std;
    using namespace UTILS;

    /**
     * 高等生物の個体を表現
     */
    class HigherOrganism : public Organism {

        void                       _addLinkageGroup(SimpleOrganism* pSO);

    protected:
        string                     orgName_;
        vector<SimpleOrganism*>    elements_; // 複数の連鎖群に関するデータを持つ。
                                              // SimpleOrganismは1個の連鎖群のみを持つ。

    public:
        HigherOrganism(const string& name) : orgName_(name) {}

        HigherOrganism(const string& name, 
                       const HigherOrganism* pMat, 
                       const HigherOrganism* pPat) ;


        HigherOrganism(const string& name, 
                       const GeneticElement* pMat,
                       const GeneticElement* pPat) ;


        // copy constructor.
        HigherOrganism(const HigherOrganism& rhs);


        virtual ~HigherOrganism(void);

        virtual void         clear(void);

        /// HigherOrganismオブジェクトを納めるメモリ領域を新たに確保し、そこへのポインタを返す。
        virtual Organism*  copy(void) const;

        HigherOrganism&    operator=(const HigherOrganism& rhs);


        /// 自分自身に突然変異を導入する。
        virtual void         mutate(void);

        // メモリのコピーの後、コピーされたオブジェクトに突然変異を導入し、そこへのポインタを返す。
        //        virtual Organism*  replicate(void) const;

        // 減数分裂。mutateは自動的には呼び出されない。戻り値は新しいオブジェクトへのポインタ。
        virtual Organism*   meiosis(void) const;

        void addGeneticElement(index_type org, index_type lg, GeneticElement* pGE);


//         virtual string      asXML(unsigned int indent=0) const;

//         virtual string      asXML(const vector<index_type>& excludes,
//                                   unsigned int indent=0) const;

//         virtual string      asXML(const map<string, string>& phenotypes,
//                                   unsigned int indent=0) const;


        /// Returns a genetic element object.
        virtual GeneticElement* getGeneticElement(index_type orig, index_type lg) const;
        
        virtual GeneticElement* getGeneticElement(index_type orig, const string& name) const;

        virtual size_type     getNuclearPhase(void)  const ;
        virtual size_type     nLinkageGroups(void)   const;
        virtual string        getName(void) const { return orgName_; }

        virtual Organism*     copulate(Organism* pOrg, const string& name="");

        virtual void          setName(const string& name) { orgName_ = name; }
    };



    //
    HigherOrganism*
    fertilize(const string& name, HigherOrganism* pM, HigherOrganism* pF);

}

#endif
