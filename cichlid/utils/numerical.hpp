#ifndef CICHLID_NUMERICAL_HPP
#define CICHLID_NUMERICAL_HPP

#include <cmath>
#include <stdexcept>
#include <cichlid/utils/defs.hpp>
//#include <cichlid/utils/exception.hpp>

namespace UTILS {

    // special functions.
    double betai(double a, double b, double x); // incomplete beta function.
    double betacf( double a , double b, double x );
    double gammln( double x );

    // statistical distributions.
    double F_cdf( double x, unsigned int f1, unsigned int f2 );
    double Student_cdf( double x, unsigned int freedom );
    double binomial_cdf( unsigned int k, unsigned int n, double p );
    double chisq_cdf( double x, unsigned int freedom );
    double Poisson_cdf( unsigned int k, double x );

    double Poisson(unsigned int x, double lambda);


    double chisq_df(double x, unsigned int freedom);

}


#endif
