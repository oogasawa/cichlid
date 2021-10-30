/* 
 * SimpleDiploidFactory.hpp : A factory class for HigherOrganism objects.
 * Time-stamp: <02/07/15 15:42:26 oogasawa> 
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

#ifndef CICHLID_SimpleDiploidFactory_HPP
#define CICHLID_SimpleDiploidFactory_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/simul/Organism.hpp>
#include <cichlid/simul/OrganismFactory.hpp>

namespace CIC {

    using namespace std;

    class GeneticElementFactory;

    /**
     * 高等生物の二倍体個体を生成するFactoryクラス。
     */
    class SimpleDiploidFactory : public OrganismFactory {

        string                 elemName_;
        GeneticElementFactory* maternalNucleus_;
        GeneticElementFactory* paternalNucleus_;

    public:

        /** Destructor.
         *  このオブジェクトは多数のGeneticElementFactoryオブジェクトへのポインタを持っているが、
         *  それらのオブジェクトのメモリ開放は行わない。
         */ 
        virtual ~SimpleDiploidFactory(void) {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~SimpleDiploidFactory";
#endif
        }
    
        /// HigherOrganismオブジェクトを新規に作成し、作成されたオブジェクトへのポインタを返す。 
        virtual Organism* getInstance(const string& id);

        /**
         * GeneticElementFactoryを新たな連鎖群として付け足す.
         * Factoryなのでshallow copyである。
         * したがってこのオブジェクトがデストラクトされるまでpGEFをdeleteしてはならない。
         * @param pGEF         GeneticElementFactoryへのポインタ。
         *                     ポインタの指し先にオブジェクトが存在していることが要請される。
         * @param geName         GeneticElementの識別子。
         * @param origin       GeneticElementFactory、すなわちシミュレーションパラメータが
         *                     父親のもの(PATERNAL)か母親のもの(MATERNAL)か、
         *                     あるいは両者共通のもの(BOTH)かを指定する。
         *                     デフォルトはBOTH。
         */
        void      addGeneticElementFactory(GeneticElementFactory* pGEF, const string& geName, int origin=BOTH);


        /// This object method returns the number of the linkage groups.
        size_type nLinkageGroups(void) const;

        /// This object function returns a SimpleDiploidFactory object data as XML format.
        string asXML(unsigned int indent=0) const;


    };

}

#endif 
