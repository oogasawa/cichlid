#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/numerical.hpp>
#include <cichlid/utils/utils.hpp>
#include <gsl/gsl_sf.h>
#include <gsl/gsl_sf_gamma.h>


namespace UTILS {

    using namespace std;

    double betai( double a, double b, double x)
    {
        gsl_sf_result res;
        double bt;
        if ( x < 0.0 || x > 1.0 )
            throw logic_error("betai: invalid argument x");
        if ( x == 0.0 || x == 1.0 )
            bt = 0.0;
        else {
            gsl_sf_lngamma_e(a+b, &res);
            double lnab = res.val;
            gsl_sf_lngamma_e(a, &res);
            double lna = res.val;
            gsl_sf_lngamma_e(b, &res);
            double lnb = res.val;
            
            bt = exp( lnab - lna - lnb + a*log(x) + b*log(1.0-x) );
        }
        //        else
        //            bt = exp( gammln(a+b) - gammln(a) - gammln(b) + a*log(x) + b*log(1.0-x) ); 
        if ( x < (a+1.0)/(a+b+2.0) )
            return bt*betacf(a,b,x)/a;
        else
            return 1.0 - bt*betacf(b,a,1.0-x)/b;
    }

    double betacf( double a , double b, double x )
    {
        const int    ITMAX = 1000;
        const double EPS   = 3.0e-7;
        
        double qap, qam,qab,em, tem, d;
        double bz, bm=1.0, bp, bpp;
        double az=1.0, am=1.0, ap, app, aold;
        int    m;
        
        qab = a+b;
        qap = a+1.0;
        qam = a-1.0;
        bz  = 1.0 - qab*x/qap;
        for (m=1; m<=ITMAX; m++) {
            em  = (double)m;
            tem = em+em;
            d   = em*(b-em)*x/((qam+tem)*(a+tem));
            ap  = az + d*am;
            bp  = bz + d*bm;
            d   = -(a+em)*(qab+em)*x/((qap+tem)*(a+tem));
            app = ap + d*az;
            bpp = bp + d*bz;
            aold = az;
            am   = ap/bpp;
            bm   = bp/bpp;
            az   = app/bpp;
            bz   = 1.0;

            if (fabs(az-aold) < (EPS*fabs(az)))
                return az;
        }
        throw runtime_error("betacf: The series has not converged yet. (Maybe, The arguments a or b are too big.)");
            
    }


    /* natural logarithm of gamma function ($\ln\Gamma(xx)$) */
    double gammln(double xx)
    {
        double x, tmp, ser;
        int    j;
        double cof[6] = {
            76.18009173,  -86.50532033, 24.01409822,
            -1.231739516, 0.120858003e-2, -0.536382e-5};
        
        ser = 1.0;
        x   = xx - ser;
        tmp = x + (double)5.5;
        tmp = tmp - (x+0.5)*log(tmp);
        
        
        for (j=0; j <= 5; j++) {
            x   = x   + (double)1.0;
            ser = ser + (double)cof[j]/x;
        }
        
        return -tmp + log(2.500662827465*ser);
    }



    // Statistical distribution.
    double Student_cdf( double x, unsigned int freedom )
    {
        if ( freedom == 0 )
            throw logic_error("Student_cdf: df must not be zero.");

        double f = static_cast<double>(freedom);
        double p = 1.0 - betai( f*0.5, 0.5, f/(f + x*x) );

        if ( x > 0 )
            return 0.5 + p/2.0;
        else if (x == 0)
            return 0.5;
        else
            return 0.5 - p/2.0;
        
    }

    double F_cdf( double x, unsigned int f1, unsigned int f2 )
    {
        if ( f1 == 0 || f2 == 0 )
            throw logic_error("F_cdf: df must not be zero.");

        double g1 = static_cast<double>(f1);
        double g2 = static_cast<double>(f2);
        return betai( g2*0.5, g1*0.5, g2/(g2+g1*x) );
    }

    double binomial_cdf( unsigned int k, unsigned int n, double p )
    {
        return betai( (double)k, (double)(n-k+1), p );
    }

    double chisq_cdf( double x, unsigned int freedom )
    {
        if ( freedom == 0 )
            throw invalid_argument("chisq_cdf: df must not be zero.");
        if ( x < 0)
            throw invalid_argument("HERED::chisq_cdf: x should be positive number.");

        double f = static_cast<double>(freedom);

        gsl_sf_result res;
        gsl_sf_gamma_inc_P_e(f*0.5, x*0.5, &res);
        return res.val;
    }

    double chisq_df( double x, unsigned int freedom )
    {
        if ( freedom >= GSL_SF_GAMMA_XMAX ) {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, 
                                            __FILE__, __LINE__);
            err.addMessage("The value of degree of freedom is too large.");
            err.addStatus("freedom", UTILS::toString(freedom));
            throw err;
        }

        double c1 = pow(2.0, 0.5*freedom)*gsl_sf_gamma(0.5*freedom);
        return 1/c1 * exp(-0.5*x) * pow(x, 0.5*freedom - 1);
    }


    double Poisson_cdf( unsigned int k, double x )
    {
        gsl_sf_result res;
        gsl_sf_gamma_inc_P_e( (double)k, x, &res );
        return res.val;
    }


    double Poisson( unsigned int x, double lambda )
    {
        gsl_sf_result res;
        gsl_sf_lnfact_e(x, &res);
        double tmp =  -lambda + x*log(lambda) - res.val;
        return exp(tmp);
    }

}
