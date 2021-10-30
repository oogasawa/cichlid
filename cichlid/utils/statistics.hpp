/* 
 * statistics.hpp : Statistical routines.
 * Time-stamp: <2002/06/26 10:18:24 oogasawa> 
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

#ifndef CICHLID_STATISTICS_HPP
#define CICHLID_STATISTICS_HPP

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/numerical.hpp>
#include <cichlid/utils/utils.hpp>

#include <gsl/gsl_errno.h>
#include <gsl/gsl_math.h>
#include <gsl/gsl_roots.h>


namespace CIC_IMPL {

    using namespace std;

    struct cdf_params {
        unsigned int    freedom;
        double          p_val;
    };
    

    double Student( double t, void* pr );
    double chisq( double t, void* pr );

    vector<double> set_interval(gsl_function F, double x1, double x2);
    vector<double> set_interval(gsl_function F, double x=0.0);

} // an end of the namespace CIC_IMPL.



namespace UTILS {

    using namespace std;

    template<class T>
    double mean(const vector<T>& data)
    {
        double sum = 0.0;
        for (size_type i=0; i<data.size(); i++)
            sum += toDouble(data[i]);
        
        return sum/(double)data.size();

    }


    
    class distribution {
    protected:

        virtual void set_gsl_function(gsl_function* F, 
                                      struct CIC_IMPL::cdf_params* p) = 0;
        virtual vector<double> set_gsl_interval(gsl_function* F, double x1, double x2)=0;
    public:
        virtual void set_degree_of_freedom(int df)=0;

        double P_value(double t);
        double threshold(double p, double a = 0.001);
    };



    class chisq : public distribution {
    protected:
        int     freedom; // degree of freedom.
        virtual void         set_gsl_function(gsl_function* F, 
                                              struct CIC_IMPL::cdf_params* p);
        virtual vector<double> set_gsl_interval(gsl_function* F, double x1, double x2);

    public:
        virtual void set_degree_of_freedom(int df) { freedom = df; }
    };


    class Student : public distribution {
    protected:
        int    freedom; // degree of freedom
        virtual void         set_gsl_function(gsl_function* F, 
                                              struct CIC_IMPL::cdf_params* p);
        virtual vector<double> set_gsl_interval(gsl_function* F, double x1, double x2);

    public:
        Student(void) : freedom(-1) {}
        virtual void set_degree_of_freedom(int df) { freedom = df; }
    };


    /**
     *   カイ自乗適合度検定の統計量を計算する。
     */
    double chi2_goodness_of_fit(const vector<double>& data, const vector<double>& pred);

    /**
     * Calculate z-statistics from multinominal distributed random variables.
     */
    //double multi_to_z(const VerticalVector<double>& p0, const VerticalVector<double>& p, 
    //                  const VerticalVector<double>& l, double n);

} // The end of the namespace UTILS.



#endif
