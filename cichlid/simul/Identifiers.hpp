/* 
 * Identifiers.hpp : Manipulation of identifiers of genes, and linkage groups.
 * Time-stamp: <02/07/15 15:47:37 oogasawa> 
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

#ifndef CICHLID_Identifiers_HPP
#define CICHLID_Identifiers_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>

namespace CIC {

    using namespace std;

    /** 
     * 様々なオブジェクトの識別子(identifier)を管理するクラス。 
     * 識別子(string型)とインデックス(index_type型)との間の相互変換を行う。
     * 同一の識別子に異なるインデックスを振ることはできない。
     */
    class Identifiers {

        vector<string>  identifiers_;
    
    public:
        /// Destructor.
        ~Identifiers(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~Identifiers";
#endif
        }

        /// Clear all the data.
        void          clear(void) { identifiers_.clear(); }

        /// Nameを加え、そのindexを返す。もし既にidが登録されていたら、そのindexを返す。
        index_type     addName(const string& id);

        /// 引数で与えられたインデックスに対応する識別子を返す。
        string         getName(index_type index) const;

        /// 引数で与えられた識別子に対応するインデックスを返す。
        index_type     getIndex(const string& id) const;

        /// 現在登録されている(互いに異なる)識別子の総数を返す。
        size_type      size(void) const { return identifiers_.size() ;}
    };


    /** @defgroup Singleton
     *  Identifiersクラスのオブジェクトに関するSingletonデザインパターンのためのglobal function.
     * @{ */

    /** GeneticElementの識別子を管理するSingleton。
     * 遺伝子座の名称には重複が許されない。
     * つまり染色体を特定しなくとも、遺伝子座の名前だけ与えれば
     * 何番染色体のどの位置にあるものかが特定できる。
     * また遺伝子座と染色体に同一の名称を付けることも考えられない。
     * したがってGeneticElementは全て１個の識別子によって識別可能であるとして良い。
     * この識別子の情報を管理しているのがこのstaticオブジェクトである。 
     */
    Identifiers& theElementNames(void);

    /** Organismの識別子を管理するSingleton。
     */
    //Identifiers& theOrganismNames(void);


    /** @} */ // end of global-function.

}

#endif
