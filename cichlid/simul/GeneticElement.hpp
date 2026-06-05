/* 
 * GeneticElement.hpp : Definition of a proxy class of genetic elements.
 * Time-stamp: <02/07/15 15:19:38 oogasawa> 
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

#ifndef CICHLID_GeneticElement_HPP
#define CICHLID_GeneticElement_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/Array2D.hpp>

namespace CIC {

    using namespace std;

    /**  遺伝因子に対して一般に許される操作を定めるプロキシクラス(純粋仮想クラス)
     *   
     *   @par 動機
     *   遺伝因子(genetic element)には(概念的に)以下のものがある。
     *   \li \c 遺伝子
     *   \li \c DNA塩基配列
     *   \li \c 染色体
     *   \li \c ミトコンドリア
     *   \li \c 葉緑体
     *   \li \c トランスポゾン
     * 
     *   これらの遺伝因子の任意の組合せにより仮想的なゲノムを
     *   自由に作り出す事が出来るようにしたい。
     *   
     *   そのために、compositeデザインパターンを採用する。
     *   すなわち、
     *   \li 各遺伝因子は共通のプロキシクラスから派生している。
     *   \li 染色体のように他の遺伝因子を(概念的に)保持するような遺伝因子の
     *       オブジェクトは、(実装において)プロキシクラスへのポインタを持つ。
     *   
     *   このクラスは、各遺伝因子を継承するプロキシクラスである。
     *   これにより、
     *   \li 家系解析のように複数の染色体からなるゲノムやミトコンドリア等を含んだ複雑な
     *   遺伝をする形質に対するシミュレーション
     *   \li 集団遺伝学のinfinite allele modelやinifinite site modelのように
     *   遺伝子のみあるいは配列のみに関するシミュレーション
     *   (ただしこの場合大量の個体に関する計算を行わなければならないので
     *   メモリを有効に使うことが必要)
     *   
     *   の両方が可能となる。
     *          
     */

    class GeneticElement {
    protected:
      /** GeneticElementから派生した、異なるクラスのオブジェクトの間でのコピーを禁ずる。
       */
        virtual GeneticElement& operator=(const GeneticElement& ge) {};

    public:    

        /************************************************
          constructor, destructor, assignment and copy 
        ************************************************/

        /// Virtual destructor.
        virtual ~GeneticElement(void) 
        {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~GeneticElement";
#endif
        }

        /** 
         * Deep copy an object.
         * @return a pointer to the new object.
         */
        virtual GeneticElement* copy(void) const=0;

        /************************************************
                set-, get- and add- methods.
        ************************************************/


        /// Returns the index of this object.
        virtual index_type      getIndex(void) const = 0;

        /// Returns the identifier of this object.
        virtual string           getName(void) const; 

        virtual index_type       getAllele(void) const { return INVALID; }

        /************************************************
                       other const methods.
        ************************************************/

       /// Output data as XML format.
        virtual string          asXML(unsigned int indent=0) const = 0;

        /// 引数excludeで指定されたインデックスを持たないGeneticElementのデータをXML形式で出力する。
        virtual string          asXML(const vector<index_type>& excludes,
                                      unsigned int indent=0) const;

      /** Returns a pointer to the object 
       *  that has an index specified by the argument idx. 
       *  If search failed, this method returns a zero pointer.
       */
        virtual GeneticElement* searchGeneticElement(index_type idx) const;

      /** Returns a pointer to the object 
       *  that has the identifier gName. 
       *  If search failed, this method returns a zero pointer.
       */
        virtual GeneticElement* searchGeneticElement(const string& gName) const;



        /************************************************
                         other methods.
        ************************************************/

        /// Mutate this object.
        virtual void            mutate(void) = 0;

      /** thisオブジェクトとpElemオブジェクトとの間の組換え体を、
       *  あたらしく作り、そのオブジェクトへのポインタをかえす。
       *  @pre pElemはthisオブジェクトと同じクラスのオブジェクトを
       *       指していなければならない。
       */
        virtual GeneticElement* recombinate(GeneticElement* pElem) const=0; 

    };

  //    typedef UTILS::Array2D<const GeneticElement*> genotype_type;

}

ostream& operator<<(ostream& dest, const CIC::GeneticElement* const source);

namespace UTILS {

    string toString(const CIC::GeneticElement* pGE);

}

#endif
