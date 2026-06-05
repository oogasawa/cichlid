/* 
 * StableGeneFactory.hpp : A virtual constructor of the Gene class.
 * Time-stamp: <02/07/23 19:43:33 oogasawa> 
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

#ifndef CICHLID_StableGeneFactory_HPP
#define CICHLID_StableGeneFactory_HPP

#include <climits>
#include <iostream>
#include <map>
#include <cichlid/simul/Gene.hpp>
#include <cichlid/simul/GeneticElementFactory.hpp>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/PrintDebug.hpp>
#include <cichlid/utils/RCPtr.hpp>
#include <cichlid/utils/utils.hpp>

namespace CIC {

    /**
     * StableGeneのファクトリークラス。
     *
     */
    class StableGeneFactory : public GeneticElementFactory {

      double mapPos_;
      double physicalPos_;
      string name_;
      map<unsigned char, double> alleleFreqs_;


    public:
        /// Default constructor.
        StableGeneFactory(void) : mapPos_(UNDEF), physicalPos_(UNDEF) {}

        /// Destructor.
        ~StableGeneFactory(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~StableGeneFactory";
#endif
        }

        /// This object method generates a new object of the class StableGene, 
        /// and returns a pointer to the object.
        GeneticElement* getInstance(const string& id) {
	  index_type    gIdx = theElementNames().addName(id);
	  unsigned char aIdx = UTILS::pick_up<unsigned char>(alleleFreqs_); 
	  StableGene* pInstance = new StableGene(gIdx, aIdx);

	  return pInstance;
        }

      /** This object method adds an index and a frequency of an allele.
       *  @param idx an allele index.
       *  @param freq the allele frequency of the index idx.
       *  @pre 0 <= freq <= 1.0
       */
        void  addAllele(unsigned char idx, double freq) {
	  alleleFreqs_[idx] = freq;
        }

        /// This object method returns the number of alleles of the gene.
        size_type nAlleles(void) const {
            return alleleFreqs_.size();
        }


        /// This object method returns the frequency of an allele.
        double getAlleleFreq(index_type idx) const {
	  map<unsigned char, double>::const_iterator itr = alleleFreqs_.find(idx);
	  return itr->second;
        }

      void setMapPos(double pos) { mapPos_ = pos; }

      void setName(const string& n) { name_ = n; }

      string  getName(void) const { return name_; }

      double getMapPos(void) const { return mapPos_; }

      double getPhysicalPos(void) const { return physicalPos_; }

        /// This object method returns a XML format string of 'this' factory object.
        virtual string asXML(unsigned int idt=0) const {

            string xml;

#ifndef CICHLID_RELEASE
            PrintDebug dbg(__FILE__, __LINE__);
            dbg.addStatus("idt", UTILS::toString(idt));
            dbg.print();
#endif

            xml = UTILS::indent(idt);
            xml +=  "<gene-parameters name=\"";
	    xml +=  getName();
	    xml += "\" ";
	    if ( getMapPos() != UNDEF ) {
	      xml += "genetic-map-position=\"";
	      xml += UTILS::toString( getMapPos() );
	      xml += "\" ";
	    }
	    xml += "type=\"stable\" >\n";

	    map<unsigned char, double>::const_iterator itr;
            for (itr = alleleFreqs_.begin(); itr != alleleFreqs_.end(); itr++) {
                xml += UTILS::indent(idt+INDENT_WIDTH);
                xml += "<allele index=\"";
                xml += UTILS::toString(itr->first);
                xml += "\"  ";
                xml += "frequency=\"";
                xml += UTILS::toString( itr->second );
                xml += "\" />\n";
            }

            xml += UTILS::indent(idt);
            xml += "</gene-parameters>";

            return xml;
        }


    };

}

#endif
