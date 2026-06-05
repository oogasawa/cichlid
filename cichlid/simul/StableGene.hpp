/* 
 * StableGene.hpp : A class of stable genes.
 * Time-stamp: <02/07/15 15:44:03 oogasawa> 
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

#ifndef CICHLID_StableGene_HPP
#define CICHLID_StableGene_HPP

#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/Gene.hpp>
#include <cichlid/simul/Identifiers.hpp>

namespace CIC {

    using namespace std;

    class GeneticElenent;

    /**
     * mutateの効果を持たない遺伝子クラス。
     */
    class StableGene : public Gene {    
        unsigned short     elemIndex_;
        unsigned char      alleleIndex_;
    
    public:

        /************************************************
          constructor, destructor, assignment and copy 
        ************************************************/

        /// Default constructor.
        StableGene(void) : elemIndex_(0), alleleIndex_(0) {}

      /** Constructor.
       * Alleleを指定して、StableGeneオブジェクトを生成する。
       * 遺伝子頻度を指定して、シミュレーションにより
       * 個々のStableGeneオブジェクトのalleleをきめるにはStableGeneFactoryクラスを
       * 使うこと。
       * @param gName  The identifier of this object.
       * @param aIdx an allele index.
       */
      StableGene(const string& gName, index_type aIdx) {
	elemIndex_ = theElementNames().addName(gName);
	alleleIndex_ = aIdx;
      }


      /** Constructor.
       *  このコンストラクタをクライアントコードから直接呼んではならない。
       *  Factoryクラスオブジェクトを介して呼ばれることが想定されている。
       */
        StableGene(index_type gene, index_type allele) 
	  : elemIndex_(gene), alleleIndex_(allele) {}

        /// Copy constructor.
        StableGene(const StableGene& rhs) {
            elemIndex_   = rhs.elemIndex_;
            alleleIndex_ = rhs.alleleIndex_;
        }

        /// Destructor. 
        virtual ~StableGene(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~StableGene(" << getIndex() << ")";
#endif
        }

        /// assignment.
        StableGene& operator=(const StableGene& rhs) {
            if (this != &rhs) {
                elemIndex_   = rhs.elemIndex_;
                alleleIndex_ = rhs.alleleIndex_;
            }
            return *this;
        }

        /// Deep copy of the object.
        virtual GeneticElement*  copy(void) const;

        /************************************************
                set-, get- and add- methods.
        ************************************************/

        /// Returns the allele index of this object.
        virtual index_type       getAllele(void) const { return alleleIndex_; }

        
        /// Returns the gene index.
        virtual index_type       getIndex(void) const { return elemIndex_; }

        // This object method returns the allele Name of this object.
        //virtual string           getValue(void) const { return toString(getAlleleIndex());}


    };

}

#endif
