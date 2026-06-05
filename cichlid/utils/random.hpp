/* random.hpp : A wrapper class of the GSL random number generator.
 * Time-stamp: <2002/06/09 16:00:56 oogasawa>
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

#ifndef CICHLID_UTILS_RANDOM_HPP
#define CICHLID_UTILS_RANDOM_HPP

#include <memory>
#include <set>
#include <stdexcept>
#include <vector>
#include <gsl/gsl_math.h>
#include <gsl/gsl_rng.h>
#include <gsl/gsl_randist.h>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/exception.hpp>

namespace UTILS {

    using namespace std;

    /**
       乱数発生ルーチン。GNU Scientific Libraryの乱数発生ルーチンのC++によるラッパークラス。
       通常、オブジェクトはSingletonとして利用される。
       このクラスのメソッドをユーザーが直接利用することはない。
    */
    class random {
    
        gsl_rng* pRNG_;
        unsigned long int seed_;
    
    public:
    
        random() : seed_(0) {
            pRNG_ = gsl_rng_alloc(gsl_rng_taus);
            gsl_rng_set(pRNG_, seed_);
        }
    
        ~random() {
            gsl_rng_free(pRNG_);
        }
    
        void init(void) {
            gsl_rng_set(pRNG_, seed_);
        }
        
        gsl_rng* getRNG(void) {
            return pRNG_;
        }
 
        /// Set a seed of the random number generator.
        void     setSeed(unsigned long int s) 
        {
            seed_ = s;
            gsl_rng_set(pRNG_, seed_);        
        }   

    };

    random&              theRandomNumber(void);

 
    void                 set_seed(unsigned long int s);

    double               rand_Flat(double a, double b);

    unsigned int         rand_N(unsigned int n);

    unsigned int         rand_Bernoulli(double prob);

    unsigned int         rand_Poisson(double lambda);

    unsigned int         pick_up(const vector<double>& freq);

  template<class T>
  T pick_up(const map<T, double>& freqs) {
    map<T, double>::const_iterator itr;
    double r = rand_Flat(0.0, 1.0);
    double f;
    for (itr = freqs.begin(); itr != freqs.end(); itr++) 
      if (r < itr->second)
	return itr->first;
      else
	r -= itr->second;
    
    // throw an exception.
    UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, __FILE__, __LINE__);
    err.addMessage("The sum of frequency may be less than 1.0.");
    err.addStatus("r", UTILS::toString(r));
    err.addStatus("freqs.size()", UTILS::toString(freqs.size()));
    throw err;
  }

  vector<unsigned int> rand_sample(size_type n, size_type k);

    vector<unsigned int> choose(size_type n, size_type k);


  /** GNU Scientifie Libraryが提供するrandom number generatorを
   *  STLから利用可能にするためのラッパークラス。
   */
    class random_number_generator {
    public:

        int operator()(int N) {
            return (int)floor(rand_Flat(0, N));
        }

    };      

}

#endif
