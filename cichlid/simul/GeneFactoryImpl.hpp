/* 
 * GeneFactoryImpl.hpp : 
 * Time-stamp: <02/05/20 17:14:43 oogasawa> 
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

#ifndef CICHLID_GeneFactoryImpl_HPP
#define CICHLID_GeneFactoryImpl_HPP

#include <string>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/ParamIDs.hpp>
#include <cichlid/simul/ParamFreqs.hpp>
#include <cichlid/utils/RCPtr.hpp>


#ifdef UNIT_TEST
class GeneFactoryImplTest;
#endif

namespace CIC {
    using namespace std;
    using namespace UTILS;

    class Gene;
    class GeneticElement;
    class GeneticElementFactory;
    class GeneFactory;
    class StableGene;


    /**
   
    */
    class GeneFactoryImpl : public RCObject { 

        UTILS::RCPtr<ParamIDs>    spAlleleIDs_;
        UTILS::RCPtr<ParamFreqs>  spAlleleFreqs_;

        /*---------------------------------------------
         * private methods.
         * これらのメソッドはGeneFactoryだけが利用可能。
         ----------------------------------------------*/
        /// 対立遺伝子の識別子と頻度の組をセットする。
        void  _addAllele(const string& id, double freq);

        /// 対立遺伝子の識別子のリスト・オブジェクトに対するスマートポインタをセットする。
        void  _setLocusIDs(const UTILS::RCPtr<ParamIDs>& spLoc);

    public:
        /// Default constructor.
        GeneFactoryImpl(void) : spAlleleIDs_(new ParamIDs), spAlleleFreqs_(new ParamFreqs) {};

        /// Destructor.
        ~GeneFactoryImpl(void) {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~GeneFactoryImpl";
#endif
        }

        Gene*   getInstance(const string& id);

        /// This object method returns the allele identifier corresponds to a given index.
        string  getAlleleID(index_type idx);

        /// This object method returns the frequency of a given allele.
        double  getAlleleFreq(index_type idx);

        /// This object method returns a vector of allele frequencies of 'this' gene.
        vector<double> getAlleleFreqs(void) {
            return spAlleleFreqs_->getFreqs();
        }

        /// This object method returns the number of alleles of 'this' gene.
        size_type nAlleles(void) const {
            return spAlleleIDs_->nIDs();
        }

        void    recast(StableGene* pG);

        void    reportStatus(unsigned int indent=0) const;

        friend class StableGeneFactory;
#ifdef UNIT_TEST
        friend class GeneFactoryImplTest;
#endif

    };

}

#endif
