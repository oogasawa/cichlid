/* 
 * ChromosomeFactory.hpp : A factory class for the class Chromosome.
 * Time-stamp: <02/07/15 15:49:03 oogasawa> 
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
#ifndef CICHLID_ChromosomeFactory_HPP
#define CICHLID_ChromosomeFactory_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/map_func.hpp>
#include <cichlid/simul/GeneticElementFactory.hpp>


namespace CIC {

    using namespace std;

    class GeneticElement;

    /** クラスChromosomeのファクトリークラス。
     * 
     */
    class ChromosomeFactory : public GeneticElementFactory {

        vector<index_type> locusOrder_;
        vector<double>     locusPos_;
        mapfunc            pMapFunc_; // pointer to a map function.

        vector<GeneticElementFactory*>      factories_;


    protected:
        // Factoryのコピー禁止
        ChromosomeFactory(const ChromosomeFactory& op) {}

    public:
        ChromosomeFactory(void) : pMapFunc_(&Haldane_rate) {}

        /// Destructor.
        ~ChromosomeFactory(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~ChromosomeFactory";
#endif
        }
    
        GeneticElement* getInstance(const string& id);

        // 子オブジェクトの管理
        /** 
         *  セントロメアからpos[cM]離れた位置に、pGEPをセットし、その遺伝子座の識別子をidとする。
         *  pGEPはポインタであるが、ポインタが指しているオブジェクトのコピーは行われない。すなわちpGEFは浅いコピーを受ける。
         *  pGEPが指しているオブジェクトをデアロケートする責任はクライアントコード側にある。
         *  つまりChromosomeFactoryのデストラクタはpGEFが指しているオブジェクトのメモリの解放を行わない。
         *  @brief A normal member function.
         *  @param pGEP GeneticElementFactoryオブジェクトへのポインタ。オブジェクトはアロケートされていなければならない。
         *  @param id   遺伝子座の識別名(遺伝子名)
         *  @param pos  遺伝子座のセントロメアからの距離。単位はセンチモルガン。負の値を取っても良い。
         */
        void            addLocus(GeneticElementFactory* pGEF, const string& id, double pos);

        /// This object method returns an ElementName corresponds to a given locus index.
        string  getElementName(index_type locIdx) const;

        index_type getElementIndex(index_type locIdx) const;
    
        /// This object method returns a locus coordinate corresponds to a given locus index.
        double  getLocusPos(index_type idx) const;

        string asXML(unsigned int indent=0) const;

        GeneticElementFactory*  getLowerFactory(index_type) const;
        size_type nLoci(void) const { return factories_.size(); }


        vector<int> simulRecombination(void) const;

        /** データメンバlocusPos_に値posをセットする。
         *  セットした後、locusPos_は昇順にソートされる。
         *  引数posが、ソートした結果何番目の要素となったか、を戻り値として返す。
         *  @param  pos 染色体上の遺伝子座の位置。セントロメアを原点とし、単位はセンチモルガンとする。
         *  @return データをセットした結果、引数posが何番目の要素となったかを返す。
         */
        index_type     _addLocusPos(double pos);

        /** 
         * GeneNameであるidを、theGeneNames()に登録する。
         * theGeneNames()内に於けるインデックスの情報を、locusIndex_データメンバに登録する。
         * その際locusIndex_ベクトルのindex番目に値を挿入する。
         * @param id        GeneName.
         * @param locIndex  An index of a locus on this chromosome.
         */
        void           _addLocusName(const string& id, index_type locIndex);



    };

}

#endif
