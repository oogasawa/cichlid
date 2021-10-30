/* 
 * statistics.cpp : Statistical routines.
 * Time-stamp: <02/06/09 11:49:18 oogasawa> 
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


#include <cichlid/utils/statistics.hpp>

namespace UTILS {



  double
  distribution::
  P_value(double t)
  {
    gsl_function F;
    struct CIC_IMPL::cdf_params* params
      = new struct CIC_IMPL::cdf_params;
    params->p_val = 1.0;
    set_gsl_function(&F, params);

    double ret = 1.0 - GSL_FN_EVAL(&F, t);
    delete params;

    return ret;
  }

  double
  distribution::
  threshold(double p, double a)
  {
    int status;
    int iterations = 0, max_iterations = 1000;
    double r;

    gsl_function* Fp = new gsl_function;
    struct CIC_IMPL::cdf_params* params 
      = new struct CIC_IMPL::cdf_params;
    params->p_val = p;
    set_gsl_function(Fp, params);

    vector<double> x = set_gsl_interval(Fp, 0.00001, 1.0);

    gsl_root_fsolver *s;
    s = gsl_root_fsolver_alloc(gsl_root_fsolver_brent);
    gsl_root_fsolver_set(s, Fp, x[0], x[1]);

    do {
      iterations++;
      status = gsl_root_fsolver_iterate(s);
      r = gsl_root_fsolver_root (s);
      x[0] = gsl_root_fsolver_x_lower(s);
      x[1] = gsl_root_fsolver_x_upper(s);
      status = gsl_root_test_interval (x[0], x[1], 0, a);
     
      if (status == GSL_SUCCESS) {
	gsl_root_fsolver_free(s);
	delete params;
	delete Fp;
	return r;
      }
        
    } while (status == GSL_CONTINUE  && iterations < max_iterations);


    gsl_root_fsolver_free(s);
    delete Fp;
    delete params;
    throw std::runtime_error("threshold: The root have not converged yet.");
  }


  // ----- class chisq -----


  void 
  chisq::
  set_gsl_function(gsl_function* Fp, struct CIC_IMPL::cdf_params* params)
  {
    if (freedom < 0)
      throw logic_error("set_gsl_function: A degree of freedom has not specified yet");
    else if (Fp == 0 )
      throw logic_error("set_gsl_function: The argument has not initialized yet"); 
    else {
      params->freedom = this->freedom;

      Fp->function  = &CIC_IMPL::chisq;
      Fp->params    = (void*)params;
    }

  }

  vector<double>
  chisq::
  set_gsl_interval(gsl_function* F, double x1, double x2)
  {

    double        x;
    vector<double> ret(2);
    ret[0] = 1e-10;
    ret[1] = 100;
    int    max = INT_MAX/2;
    
    double y0 = GSL_FN_EVAL(F, ret[0]);
    double y1 = GSL_FN_EVAL(F, ret[1]);
    
    while ( y0*y1 >= 0 ) {
      ret[1] *= 2;
      y1 = GSL_FN_EVAL(F, ret[1]);
        
      if (ret[1] > max) 
	throw runtime_error("chisq::set_gsl_interval: interval became too large.");
    }

    return ret;
  }

  // ----- class Student -----

  void 
  Student::
  set_gsl_function(gsl_function* Fp, struct CIC_IMPL::cdf_params* params)
  {
    if (freedom < 0)
      throw logic_error("set_gsl_function: A degree of freedom has not specified yet");
    else if (Fp == 0 )
      throw logic_error("set_gsl_function: The argument has not initialized yet"); 
    else {
      params->freedom = this->freedom;

      Fp->function  = &CIC_IMPL::Student;
      Fp->params    = (void*)params;
    }
  }


  vector<double>
  Student::
  set_gsl_interval(gsl_function* Fp, double x1, double x2)
  {
    return CIC_IMPL::set_interval(*Fp, x1, x2);
  }


  double chi2_goodness_of_fit(const vector<double>& data, const vector<double>& pred)
  {
    double stat = 0.0;
    if ( data.size() == pred.size() ) {
      for (CIC::size_type i=0; i<data.size(); i++) 
	stat += (data[i] - pred[i])*(data[i]-pred[i])/pred[i];
    }
    else
      throw invalid_argument("chi2_goodness_of_fit");

    return stat;
  }


  /**
   * Calculate z-statistics from multinominal distributed random variables.
   * @param p0 A random variable (vector) of null hypothesis.
   * @param p  An obserbed data.
   * @param l  A weight vector.
   * @param n  Sample size.
   */
  /*
    double multi_to_z(const VerticalVector<double>& p0, const VerticalVector<double>& p, 
    const Verticalvector<double>& l, double n)
    {

    double z;
    Matrix V = diag(p0) - p0 * trans(p0);
    double numerator   = trans(l)*(p - p0);
    double denominator = trans(l)*V*l;

    return sqrt(n)*numerator/sqrt(denominator);
    }
  */

} // The end of the namespace UTILS.


namespace CIC_IMPL {

  // ----- non-member functions -----

  double
  chisq( double t, void* pr )
  {
    struct cdf_params* params = (struct cdf_params*)pr;
    if (t > 0.0) 
      return ( UTILS::chisq_cdf(t, params->freedom) - (1.0 - params->p_val) );
    else
      throw std::runtime_error("chisq: invalid argument range.");
  }
    
  double
  Student( double t, void* pr )
  {
    struct cdf_params* params = (struct cdf_params*)pr;
    return ( UTILS::Student_cdf(t, params->freedom) - (1.0 - params->p_val) );
  }


  vector<double> set_interval(gsl_function F, double x1, double x2)
  {
    double f1, f2;
    vector<double> ret(2);
    const double FACTOR = 2.0; 
    const int    NTRY   = 100;

    if ( x1 == x2 ) 
      throw runtime_error("set_interval: Bad initial range");
        
    f1 = GSL_FN_EVAL(&F, x1);
    f2 = GSL_FN_EVAL(&F, x2);    
        
    for (int i=0; i<NTRY; i++) {
      if (f1*f2 < 0.0) {
	ret[0] = x1, ret[1] = x2;
	return ret;
      }
      else if ( fabs(f1) < fabs(f2) ) {
	x1 += (x1 - x2)*FACTOR;
	f1 = GSL_FN_EVAL(&F, x1);
      }
      else {
	x2 += (x2 - x1)*FACTOR;
	f2 = GSL_FN_EVAL(&F, x2);
      }        
    }
        
    ret[0] = ret[1] = 0.0;
    return ret;        
        
  }

    
  vector<double> set_interval(gsl_function F, double x)
  {
    return set_interval(F, 0.00001, x);
  }
    
}
