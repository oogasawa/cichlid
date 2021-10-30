/* 
 * LGMatrix.cpp : A class of Transition Matrixes of
 *                  Lander-Green Algorithm.
 * Time-stamp: <02/05/20 16:06:10 oogasawa> 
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

#include <cmath>
#include <cichlid/utils/utils.hpp>
#include <cichlid/utils/LGMatrix.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace UTILS {

    /** This function compaires elements of two vectors, 
     *  and counts the number of different elements between them.
     *  For example, when v1 = (0, 1, 1) and v2 = (0, 1, 0),
     *  this function returns 1. 
     *  ベクトルの長さが違う場合、２つのベクトルが同じ長さになるように
     *  短い方のベクトルの右側に0が詰められる。
     *  例えば, v1 = (0, 1, 1), v2=(0, 1, 0, 1)のとき、
     *  v1は(0, 1, 1, 0)に変換された後、v2と比較される。
     *  したがってこの場合、この関数は値2を返す。
     */

    size_type
    LGMatrix::
    countDifference(const vector<bool>& v1, const vector<bool>& v2) 
    {

        size_type sz;
        size_type count = 0;
        const vector<bool>* pShort = 0;
        const vector<bool>* pLong  = 0;

        if (v1.size() < v2.size()) {
            pShort = &v1;
            pLong  = &v2;
        }
        else {
            pShort = &v2;
            pLong  = &v1;
        }
        
        sz = pShort->size();
        for (size_type i=0; i<sz; i++)
            if (v1[i] != v2[i])
                count++;
    
        for (size_type i=sz; i<pLong->size(); i++)
            if ((*pLong)[i] == true)
                count++;

        return count;
    }


    /** 
     *
     */
    double 
    LGMatrix::
    getProb(index_type i, index_type j, unsigned int t) const
    {
        if ( i < nStates() && j < nStates() && t < nLoci() ) {
            vector<bool> vec1 = UTILS::toBinaryVector(i);
            vector<bool> vec2 = UTILS::toBinaryVector(j);
            size_type df = countDifference(vec1, vec2);

            double r = abs( recombRates_[t] - recombRates_[t+1] );
            double ret = 0.0;
#ifndef CICHLID_RELEASE
            UTILS::PrintDebug dbg(__FILE__, __LINE__);
            dbg.addStatus("i", UTILS::toString(i));
            dbg.addStatus("j", UTILS::toString(j));
            dbg.addStatus("t", UTILS::toString(t));
            dbg.addStatus("df", UTILS::toString(df));
            dbg.addStatus("r", UTILS::toString(r));
            dbg.addStatus("pow(r, df)", UTILS::toString(pow(r, (int)df)));
            dbg.addStatus("pow(1-r, nf-df)", 
                          UTILS::toString(pow(1.0-r, (int)(nNonFounders_-df))));
            dbg.print();
#endif
            return pow(r, (int)df) * pow(1.0-r, (int)(nNonFounders_-df));
        }
        else {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT,
                                            __FILE__, __LINE__);
            err.addStatus("i", UTILS::toString(i));
            err.addStatus("j", UTILS::toString(j));
            err.addStatus("t", UTILS::toString(t));
            err.addStatus("number of states", UTILS::toString(nStates()));
            err.addStatus("number of loci", UTILS::toString(nLoci()));
            throw err;
        }
    }

}
