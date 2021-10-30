/* 
 * Gene.hpp : A class of stable genes.
 * Time-stamp: <02/07/15 15:19:08 oogasawa> 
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

#ifndef CICHLID_Gene_HPP
#define CICHLID_Gene_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/GeneticElement.hpp>

namespace CIC {
    using namespace std;
    /**
     *  遺伝子クラスに対する共通のインタフェイスを定めるためのクラス。
     */
    class Gene : public GeneticElement {    
    protected:
      /** Geneクラスから派生する、異なるクラスの間の代入を禁ずる。 */
        Gene& operator=(const Gene&) {}

    public:
        /************************************************
          constructor, destructor, assignment and copy 
        ************************************************/


        /// Destructor. 
        virtual ~Gene(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~Gene";
#endif
        }

      /** Deep copy of an object.
       * @return a pointer to the new object.
       */
       virtual GeneticElement*  copy(void) const= 0;

        /************************************************
                   set-, get- and add- methods.
        ************************************************/

        /// Returns the index of this object.
        virtual index_type       getIndex(void) const = 0;

        /// Returns the allele index of this object.
        virtual index_type       getAllele(void) const=0;


        /************************************************
                       other const methods.
        ************************************************/
      /** thisオブジェクトとpElemオブジェクトとの間の組換え体を、
       *  あたらしく作り、そのオブジェクトへのポインタをかえす。
       *  @pre pGEはthisオブジェクトと同じクラスのオブジェクトを指していなければならない。
       */
        virtual GeneticElement*  recombinate(GeneticElement* pGE) const; 

        /// Returns a XML format string of this object.
        virtual string           asXML(unsigned int indent=0) const;

        /// Returns a XML format string of this object, 
        /// if the index of this object is not in the argument excludes.
        /// Else, null string is returned.
        virtual string           asXML(const vector<index_type>& excludes, 
                                       unsigned int indent=0) const;


        /// This object function returns a pointer to 'this' object, 
        /// if the index of 'this' object is equal to the argument.
        /// Else, returns the null pointer.
        virtual GeneticElement*  searchGeneticElement(index_type geneIndex) const {
            if ( geneIndex == getIndex() )
                return const_cast<Gene*>(this);
            else
                return 0;
        }


        /************************************************
                         other  methods.
        ************************************************/

        /// Mutate.
        virtual void             mutate(void) {} // do nothing.


        // Returns the allele Name of this object.
      //virtual string           getValue(void) const { return getAlleleIndex();}
    };

}

#endif
