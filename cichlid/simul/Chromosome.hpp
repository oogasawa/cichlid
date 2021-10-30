/* 
 * Chromosome.hpp : A chromosome class.
 * Time-stamp: <02/07/15 16:18:35 oogasawa> 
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

#ifndef CICHLID_Chromosome_HPP
#define CICHLID_Chromosome_HPP

#include <string>
#include <vector>
#include <cichlid/utils/random.hpp>
#include <cichlid/simul/GeneticElement.hpp>
#include <cichlid/simul/Identifiers.hpp>

namespace CIC {

    using namespace std;
    using namespace UTILS;

    class ChromosomeFactory;

    /** 
     * １本の染色体を表すクラス。他のGeneticElementの列を所有する。
     * GeneticElementの間の距離はセントロメアを原点とした遺伝地図距離で計られる。
     * 単位はセンチモルガン。
     * 
     */
    class Chromosome : public GeneticElement {

        index_type              Index_;
        vector<GeneticElement*> loci_;

        // 染色体の設定。遺伝子座の距離の情報を持つ。
        ChromosomeFactory*      pFactory_;

    public:
        /// 
        Chromosome( index_type index,  ChromosomeFactory* pCF )
            : Index_(index), pFactory_(pCF) {}

        Chromosome( const string& name, ChromosomeFactory* pCF )
            : Index_( theElementNames().addName(name) ), pFactory_(pCF) {}
       
        virtual ~Chromosome(void);
        virtual void             clear(void);

        virtual GeneticElement*  copy(void) const;
        virtual void             mutate(void);
        virtual GeneticElement*  recombinate(GeneticElement* pGE) const;

        virtual string           asXML(unsigned int indent=0) const;
        virtual string           asXML(const vector<index_type>& excludes,
                                       unsigned int indent=0) const;

        virtual string           getName(void) const { return theElementNames().getName(Index_); }
        virtual index_type       getIndex(void) const { return Index_; }

        size_type                nLoci(void) const { return loci_.size(); }
        string                   getElementName(index_type locIndex)   const;
        index_type               getElementIndex(index_type locIndex) const;
        double                   getLocusPos(index_type locIndex) const; 

        virtual void  setName(const string& name) {Index_ = theElementNames().addName(name);}

        // 子オブジェクトの管理
        /// 染色体にGeneticElementを加える。Deep copyされる。
        virtual void             addElement(GeneticElement*);

        /// 染色体が持っているGeneticElementへのポインタを返す。Shallow copy。
        virtual GeneticElement*  getElement(index_type locIndex) const;


        virtual GeneticElement* searchGeneticElement(index_type idx) const;

        /// This object method returns null string.
        virtual string           getValue(void) const { return ""; }

    };

}

#endif
 
