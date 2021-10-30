/* 
 * Organism.hpp : Abstract class of organism classes.
 * Time-stamp: <02/07/16 12:04:22 oogasawa> 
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

#ifndef CICHLID_Organism_HPP
#define CICHLID_Organism_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/Array2D.hpp>
#include <cichlid/simul/GeneticElement.hpp>

namespace CIC {

    using namespace std;
    using namespace UTILS;


    /**
     * 生物界の様々な種の個体を表現するためのプロキシクラス。
     */
    class Organism {

    public:
        virtual ~Organism(void) {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~Organism";
#endif
        }

        virtual void         clear(void) = 0;

        /// Organismオブジェクトを納めるメモリ領域を新たに確保し、そこへのポインタを返す。
        virtual Organism*  copy(void) const = 0;

        /// 自分自身に突然変異を導入する。
        virtual void         mutate(void) = 0;

        // メモリのコピーの後、コピーされたオブジェクトに突然変異を導入し、そこへのポインタを返す。
        virtual Organism*  replicate(void) const {
            Organism* pInd = this->copy();
            pInd->mutate();
            return pInd;
        }

        // 減数分裂。mutateは自動的には呼び出されない。戻り値は新しいオブジェクトへのポインタ。
        virtual Organism*   meiosis(void) const = 0;


        virtual string      asXML(unsigned int indent=0) const;

        virtual string      asXML(const vector<index_type>& excludes,
                                  unsigned int indent=0) const;


        /// Returns a genetic element object.
        virtual GeneticElement* getGeneticElement(index_type lg, index_type orig) const = 0;
        
        virtual GeneticElement* getGeneticElement(index_type orig, const string& name) const =0;

        virtual size_type     getNuclearPhase(void)  const = 0;
        virtual size_type     nLinkageGroups(void)   const = 0;
//        virtual gender_type   getGender(void) const = 0;
        virtual string        getName(void) const = 0;

        virtual Organism*     copulate(Organism* pOrg, const string& name="") = 0;

        virtual void          setName(const string& name) = 0;
 //        virtual void          setGender(gender_type g) = 0;

    };



    //
    Organism*
    fertilize(const string& name, Organism* pM, Organism* pF);

}

#endif
