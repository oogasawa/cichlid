/* 
 * GeneticElementFactory.hpp : A virtual constructor of GeneticElement.
 * Time-stamp: <02/07/23 18:07:57 oogasawa> 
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

#ifndef CICHLID_GeneticElementFactory_HPP
#define CICHLID_GeneticElementFactory_HPP

#include <cfloat>
#include <cichlid/utils/defs.hpp>

namespace CIC {

    class GeneticElement;

    /** GeneticElementオブジェクトを生成するときのインタフェイスを規定するプロキシクラス。
     * 
     */
    class GeneticElementFactory {

    protected:
        // Assignment operation is forbidden.
        virtual GeneticElementFactory& operator=(const GeneticElementFactory& op) {}

    public:

      static const double UNDEF=DBL_MAX;

        /// (Virtual) destructor.
        virtual ~GeneticElementFactory(void) {
#ifndef CICHLID_RELEASE
            if (UTILS::DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~GeneticElementFactory";
#endif
        }

        virtual GeneticElement*        getInstance(const string& id) = 0;

        virtual string asXML(const unsigned int indent=0) const = 0;

      virtual void setMapPos(double) {};
      virtual void setPhysicalPos(double) {};
      virtual void setName(const string&) {};
      virtual string getName(void) const { return ""; }
      virtual double getMapPos(void) const { return UNDEF;}
      virtual double getPhysicalPos(void) const { return UNDEF;}

    };

}

#endif
