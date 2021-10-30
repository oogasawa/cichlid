/*
 * InfiniteSiteModel.cpp : A chromosome class.
 * Time-stamp: <2002/06/20 16:13:00 oogasawa> 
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
#include <algorithm>
#include <cichlid/simul/InfiniteSiteModel.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {

   
    InfiniteSiteModel::
    ~InfiniteSiteModel(void)
    {
#ifndef CICHLID_RELEASE
        if (DEBUG_DESTRUCTOR)
            DEBUG_OUT << " ~InfiniteSiteModel ";
#endif
    }

    /** 引数sitesで指定されるサイトのうち、染色体中に存在するもの(mutantであるもの)
       がどれで、存在しないもの(野生型であるもの)がどれであるかを、
       ビットパターンとしてかえす。

       たとえば
       @li サイト0がmutantの場合、戻り値は1
       @li サイト1がmutantの場合、戻り値は2
       @li サイト0, 1がmutantの場合、戻り値は3
       @li サイト2がmutantの場合、戻り値は4
       等々。

       このメソッドは主に連鎖不平衡の計算に用いられる。
    */
    unsigned int
    InfiniteSiteModel::
    hasSites(const vector<double>& sites) const
    {
        unsigned int ret = 0;
        unsigned int bit;

        for (size_type i=0; i<sites.size(); i++) {

            if ( hasSite( sites[i] ) ) {
                bit = 1;
                bit <<=i;
                ret += bit;
            }
            
        }

        return ret;

    }
    

    /** 引数s1, s2で指定される2つのサイトのうち、染色体中に存在するもの(mutantであるもの)
       がどれで、存在しないもの(野生型であるもの)がどれであるかを、
       ビットパターンとしてかえす。

       つまり、
       @li サイトs1, s2とも野生型の場合、戻り値は0
       @li サイトs1がmutantの場合、戻り値は1
       @li サイトs2がmutantの場合、戻り値は2
       @li サイトs1, s2がmutantの場合、戻り値は3
       等々。
       
       このメソッドは主に連鎖不平衡の計算に用いられる。
    */
    unsigned int
    InfiniteSiteModel::
    hasSites(double s1, double s2) const
    {
        unsigned int ret = 0;

        if ( hasSite(s1) ) // s1はmutant.
            ret += 1;
        if ( hasSite(s2) ) // s1はmutant.
            ret += 2;
        
        return ret;

    }        






    unsigned int 
    countMismatch(const InfiniteSiteModel* pC1, const InfiniteSiteModel* pC2)
    {
        size_type i, j, count;
        //        i=j=0;


        set<double>::const_iterator itr1, itr2;

        set<double> sites1 = pC1->getSites();
        set<double> sites2 = pC2->getSites();

        count = sites1.size() + sites2.size();
        for  (itr1=sites1.begin(); itr1 != sites1.end(); itr1++) {
            itr2 = sites2.find(*itr1);
            if (itr2 != sites2.end()) 
                count -= 2;
        }
        
        return count;
    }


}

