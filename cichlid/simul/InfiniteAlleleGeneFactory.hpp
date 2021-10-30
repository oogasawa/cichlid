/* 
 * InfiniteAlleleGeneFactory.hpp : A virtual constructor of the Gene class.
 * Time-stamp: <02/07/15 16:15:22 oogasawa> 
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

#ifndef CICHLID_InfiniteAlleleGeneFactory_HPP
#define CICHLID_InfiniteAlleleGeneFactory_HPP

#include <iostream>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/Gene.hpp>
#include <cichlid/simul/GeneticElementFactory.hpp>
#include <cichlid/utils/PrintDebug.hpp>
#include <cichlid/utils/RCPtr.hpp>


namespace CIC {

    /**
     * InfiniteAlleleGeneのファクトリークラス。
     *
     */
    class InfiniteAlleleGeneFactory : public GeneticElementFactory {

        map<index_type, double> alleleFreqs_;  
        double         mutationRate_;

    public:

        /************************************************
          constructor, destructor, assignment and copy 
        ************************************************/


        /// Default constructor.
        InfiniteAlleleGeneFactory(void) { } // do nothing.

        /// Destructor.
        ~InfiniteAlleleGeneFactory(void) {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~InfiniteAlleleGeneFactory";
#endif
        }

        /// This object method generates a new object of the class InfiniteAlleleGene, 
        /// and returns a pointer to the object.
        GeneticElement* getInstance(const string& name) {
            index_type aIdx = pick_up(alleleFreqs_);
            index_type gIdx = theElementNames().addName(name);
#ifndef CICHLID_RELEASE
            PrintDebug dbg(__FILE__, __LINE__);
            dbg.addStatus("aIdx", toString(aIdx));
            dbg.addStatus("gIdx", toString(gIdx));
            dbg.addStatus("gene name", name);
            dbg.print();
#endif
            InfiniteAlleleGene* pInstance      = new InfiniteAlleleGene(gIdx, aIdx, mutationRate_);


            // search the maximum value of allele indexes.
            map<index_type, double>::const_iterator itr;
            index_type max = 0;
            for (itr=alleleFreqs_.begin(); itr != alleleFreqs_.end(); itr++)
                if ( max < itr->first )
                    max = itr->first;

            theInfiniteAlleleIndexes().addGene(gIdx, max);

            return pInstance;
        }

        /************************************************
                  add-, get- and set- methods
        ************************************************/        

        /** Add an allele.
         * @param freq 対立遺伝子頻度。freqは0以上1以下。
         * @pre   このオブジェクトに登録されている対立遺伝子頻度の総和は1.0以下。
         * @post  このメソッドの呼び出し前、thisオブジェクトにn個の対立遺伝子頻度が登録されていたとすると、
         *        このメソッドの呼び出しによりnなるallele indexをもつ対立遺伝子の頻度がfreqとなる。
         */
        void   addAllele(index_type idx, double freq) {
            alleleFreqs_[idx] = freq;
        }

        /// This object method returns the frequency of an allele.
        double getAlleleFreq(index_type aIdx) const {
            map<index_type, double>::const_iterator itr;
            itr = alleleFreqs_.find(aIdx);
            if ( itr != alleleFreqs_.end() ) {
                return itr->second;
            }
            else {
                UTILS::RecoverableException err(UTILS::Exception::ARGUMENT,
                                                __FILE__, __LINE__);
                err.addStatus("allele index", UTILS::toString(aIdx));
                err.addStatus("number of alleles", UTILS::toString(alleleFreqs_.size()));
                throw err;
            }
                                                
        }

        /** Set a mutation rate.
         * @param mu mutation rate. The rate should be greater than 0 and lesser than 1.0.
         */
        void setMutationRate(double mu) {
            mutationRate_ = mu;
        }

        /************************************************
                      other const methods. 
        ************************************************/


        /// Returns a XML format string of 'this' factory object.
        virtual string asXML(const unsigned int idt=0) const {

            string xml;

            xml = UTILS::indent(idt);
            xml += "<gene-parameters type=\"infinite allele\">\n";

            for (size_type i=0; i<nAlleles(); i++) {
                xml += UTILS::indent(idt+INDENT_WIDTH);
                xml += "<allele index=\"";
                xml += UTILS::toString(i);
                xml += "\"  ";
                xml += "frequency=\"";
                xml += UTILS::toString( getAlleleFreq(i) );
                xml += "\" />\n";
            }

            xml += UTILS::indent(idt);
            xml += "</gene-parameters>";

            return xml;
        }

        /// Returns the number of alleles of the gene.
        size_type nAlleles(void) const {
            return alleleFreqs_.size();
        }


    };

}

#endif
