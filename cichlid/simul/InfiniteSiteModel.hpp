/* 
 * InfiniteSiteModel.hpp : A class of genetic element for infinite site model.
 * Time-stamp: <02/07/15 15:27:38 oogasawa> 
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

#ifndef CICHLID_InfiniteSiteModel_HPP
#define CICHLID_InfiniteSiteModel_HPP

#include <cmath>
#include <string>
#include <vector>
#include <cichlid/utils/random.hpp>
#include <cichlid/simul/GeneticElement.hpp>
#include <cichlid/simul/Identifiers.hpp>



namespace CIC {

    using namespace std;
    using namespace UTILS;

    /** 
     * Infinite Site Modelに従う1本の染色体を表すクラス。
     * 各locusはbi-allelicであると仮定される。
     * 
     */
    class InfiniteSiteModel : public GeneticElement {
     public:

        /// Destructor.
        virtual ~InfiniteSiteModel(void);

        virtual void             clear(void) = 0;

        virtual GeneticElement*  copy(void) const = 0;

    /** 染色体のある領域で起こる突然変異の数はPoisson分布に従うものとする。
        Poisson分布は世代あたり、染色体あたりの突然変異回数を与える。
        与えられた回数の突然変異を染色体に一様に分布させる。
    */
        virtual void             mutate(void) = 0;

        virtual GeneticElement*  recombinate(GeneticElement* pGE) const = 0;

        virtual string           asXML(unsigned int indent=0) const = 0;

        virtual string           getName(void) const=0;
        virtual index_type       getIndex(void) const=0;

        /** 減数分裂あたりの突然変異の個数の平均値を返す。 */
        virtual double           getLambda(void) const =0;

        /** サイトの位置を表す座標の範囲の下限を返す */
        virtual double           getRangeFrom(void) const =0;

        /** サイトの位置を表す座標の範囲の上限を返す */
        virtual double           getRangeTo(void) const =0;

        /** サイトが存在し得る座標の範囲の長さを返す */
        virtual double           getLength(void) const 
        { 
            return fabs(getRangeFrom() - getRangeTo()); 
        }


        /** オブジェクトが持っているサイトを全て返す */
        virtual set<double> getSites(void) const=0;

        /** オブジェクトが持っている、fからtの範囲にあるサイトを全て返す */
        virtual set<double> getSites(double f, double t) const=0;


        virtual double getSite(index_type i) const =0;

        virtual size_type nSites(void) const = 0;

        /** オブジェクトが持っているサイトを、引数sitesであたえられたものにする。 
            オブジェクトがこれまで持っていたサイトは破棄される。*/
        virtual void        setSites(const set<double>& sites) = 0;

        /** オブジェクトに、引数siteで指定されたサイトを新たに加える */
        virtual void        addSites(const set<double>& sites) =0;

        /** この染色体が引数で指定されたサイトを持っているか
            (指定されたサイトが変異しているかどうか)をビットベクトルの形でかえす。
         */
        virtual unsigned int hasSites(const vector<double>& sites) const;
        
        /** この染色体が引数で指定されたサイトを持っているか
            (指定されたサイトが変異しているかどうか)をビットベクトルの形でかえす。
         */
        virtual unsigned int hasSites(double s1, double s2) const;

        /** この染色体がsなるサイトを持っているかどうかを返す。*/
        virtual bool hasSite(double s) const = 0;


        virtual void setName(const string& name) =0;

    };

    unsigned int 
    countMismatch(const InfiniteSiteModel* pC1, const InfiniteSiteModel* pC2);



} // The end of the namespace. 

#endif
