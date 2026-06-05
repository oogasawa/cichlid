/* 
 * InfiniteAllelGene.hpp : A class of stable genes.
 * Time-stamp: <02/07/15 15:24:23 oogasawa> 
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

#ifndef CICHLID_InfiniteAlleleGene_HPP
#define CICHLID_InfiniteAlleleGene_HPP

#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/Gene.hpp>
#include <cichlid/simul/GeneticElement.hpp>
#include <cichlid/simul/Identifiers.hpp>

namespace CIC {
    using namespace std;
    using namespace UTILS;

    /** InfiniteAlleleGeneのallele indexを管理するためのクラス。
     * InfiniteAlleleGeneで突然変異が起こった際、新しく作られたalleleには
     * 必ず今まで使われていないindexを割り当てなければならない。
     * このクラスは、遺伝子(InfiniteAlleleGeneオブジェクト)毎に、
     * 今まで使われたallele indexの最大値を記憶している。
     * そして、getNewIndex()メソッドにより、新しいindexを返す。
     */
    class InfiniteAlleleIndexes {
        map<index_type, index_type>  alleleIndexes_;
    public:

        typedef unsigned int allele_type;

        /** Returns a new allele index.
         *  引数gIdxで指定されるInfiniteAlleleGeneオブジェクトに対して
         *  これまでに使われていない新しいallele indexを生成して返す。
         *  
         *  @param gIdx InfiniteAlleleGeneオブジェクトを特定するgene Index.
         *
         *  @pre 
         *   @li 引数gIdxはInfiniteAlleleGeneオブジェクトを表すものでなければならない。
         *       他のオブジェクトを指していたり、何も表さないものであってはならない。
         *   @li InfiniteAlleleIndexesはSingletonとして使われていること。
         *       このクラスのオブジェクトが複数あってはならない。
         *
         */
        index_type getNewIndex(index_type gIdx)  {
            ++(alleleIndexes_[gIdx]);
            return alleleIndexes_[gIdx];
        }

        /** InfiniteAlleleGeneオブジェクトを登録する。
         *  @param gIdx InfiniteAlleleGeneオブジェクトを特定するgene Index.
         *  @param aIdx allele indexの初期値。以後生成されるallele indexはこの値よりも大きい値となる。
         *  @pre
         *   @li 引数gIdxはInfiniteAlleleGeneオブジェクトを表すものでなければならない。
         *       他のオブジェクトを指していたり、何も表さないものであってはならない。
         */
        void       addGene(index_type gIdx, index_type aIdx=0) {
            alleleIndexes_[gIdx] = aIdx;
        }

        /** InfiniteAlleleGeneオブジェクトの登録を解除する。
         *  @param gIdx InfiniteAlleleGeneオブジェクトを特定するgene Index.
         *  @pre
         *   @li 引数gIdxはInfiniteAlleleGeneオブジェクトを表すものでなければならない。
         *       他のオブジェクトを指していたり、何も表さないものであってはならない。
         */
        void       removeGene(index_type gIdx) {
            alleleIndexes_.erase(gIdx);
        }
        
    };

    /// InfiniteAlleleIndexesクラスのSingleton。
    InfiniteAlleleIndexes& theInfiniteAlleleIndexes(void);


    /**
     * 突然変異によりかならず新しい対立遺伝子が出来ると仮定した、遺伝子座クラス。
     * 突然変異率はどの対立遺伝子についても同じであるとする。(対立遺伝子毎に突然変異率が異なることはないとする。)
     */
    class InfiniteAlleleGene : public Gene {    
        index_type                    geneIndex_;
        index_type                    alleleIndex_;
        double                        mutationRate_;

    public:

        /************************************************
          constructor, destructor, assignment and copy 
        ************************************************/

        /// Constructor.
        InfiniteAlleleGene(index_type gIdx, index_type aIdx=0, double mut=0.0)
            : geneIndex_(gIdx), alleleIndex_(aIdx), mutationRate_(mut) 
        { 
            theInfiniteAlleleIndexes().addGene(gIdx, aIdx);
        }

        /// Destructor. 
        virtual ~InfiniteAlleleGene(void) {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~InfiniteAlleleGene(" << getName() << ") ";
#endif
            theInfiniteAlleleIndexes().removeGene(getIndex());
        }


        /// Deep copy of the object.
        virtual GeneticElement*  copy(void) const;


        /************************************************
                  add-, get- and set- methods
        ************************************************/        

        /// Returns the index of this allele.
        virtual index_type       getAllele(void) const { return alleleIndex_; }

        /// Returns the identifier of this gene.
        virtual string           getName(void) const;

        /// Returns the index of this gene.
        virtual index_type       getIndex(void) const { return geneIndex_; }

        /// Set (modify) the Name of this gene.
        virtual void       setName(const string& id) { geneIndex_ = theElementNames().addName(id); }

        /// Set a mutation rate to this gene.
        void               setMutationRate(double r) { mutationRate_ = r; }

        /************************************************
                      other const methods. 
        ************************************************/
        
        /// Output data as a XML format string.
        virtual string           asXML(unsigned int indent=0) const;

        /// Output data as a XML format string, unless the index to this is not in the argument exclude.
        virtual string           asXML(const vector<index_type>& excludes,
                                       unsigned int indent=0) const;

        /************************************************
                          other methods. 
        ************************************************/

        /// Mutate the gene.
        virtual void             mutate(void);

    };

}

#endif
