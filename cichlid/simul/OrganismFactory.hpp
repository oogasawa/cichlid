/* 
 * OrganismFactory.hpp : An abstract factory class for Organism objects.
 * Time-stamp: <2002/06/12 11:58:47 oogasawa> 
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

#ifndef CICHLID_OrganismFactory_HPP
#define CICHLID_OrganismFactory_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>

namespace CIC {

    using namespace std;
    using namespace UTILS;
    class Organism;


    /**
     * 生物界の様々な生物種の個体オブジェクト(Organismから継承されるクラスのオブジェクト)を生成するためのFactoryクラス。
     * Factory Methodデザインパターンを使用している。
     * OrganismFactoryから継承されるクラスはそれぞれ、どんなオブジェクトをどのような方法で生成するか、によって
     * 区別される。すなわち、同じオブジェクトを生成するFactory具象クラスが複数存在し得る。
     * それらはオブジェクトの生成方法が異なるために別のクラスになっているわけである。
     * 例えば、実験データをそのままOrganismオブジェクトにセットする場合や、ある与えられたパラメータにしたがって
     * シミュレーションを行いその結果をOrganismオブジェクトにセットするものなどが考えられる。
     */
    class OrganismFactory {

    public:

        /// Destructor.
        virtual ~OrganismFactory(void) {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~OrganismFactory";
#endif
        }
    
        /// Organismオブジェクトを新規に作成し、作成されたオブジェクトへのポインタを返す。
        virtual Organism* getInstance(const string& id) = 0;

        virtual string asXML(unsigned int indent=0) const = 0;

    };

}

#endif 
