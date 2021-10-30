
#include <cichlid/utils/exception.hpp>
#include <cichlid/simul/map_func.hpp>

namespace CIC {

    /** \defgroup map map functions
     *
     * Genetic map functions and their inverse functions.
     * The Unit of genetic distance is Morgan.(Not centi Morgan.)
     *
     * @{ 
     */

    /** Haldane's (inverse) map function.
     *  This function converts genetic distance to recombination rate.
     *  This function assumes no chiasma interference.
     *  @param dist genetic distance.
     *  @return recombination rate.
     *  @pre dist >=0.
     *  @post 0<= return value < 0.5
     */    
    double
    Haldane_rate(double dist)
    {
        return 0.5 * (1 - exp( -2*fabs(dist) ) );
    }
    
    /** Kosambi's map function.
     *  This function converts recombination rate to genetic map distance.
     *  @param  rate recombination rate.
     *  @return genetic map distance.
     *  @pre    0<=rate<0.5
     *  @post   return value >= 0
     */    
    double
    Haldane_distance(double rate)
    {
        return -0.5 * log(1-2*rate);
    }
    

    /** Kosambi's (inverse) map function.
     *  This function converts genetic distance to recombination rate.
     *  @param dist genetic distance.
     *  @return recombination rate.
     *  @pre dist >=0.
     *  @post   0<=return value<0.5
     */    
    double
    Kosambi_rate(double dist)
    {
        return 0.5 * (exp(4*dist)-1)/(exp(4*dist)+1);
    }
    
    /** Kosambi's map function.
     *  This function converts recombination rate to genetic map distance.
     *  @param  rate recombination rate.
     *  @return genetic map distance.
     *  @pre    0<=rate<0.5
     *  @post   return value >= 0
     */    
    double
    Kosambi_distance(double rate)
    {
        return 0.25 * log( (1+2*rate)/(1-2*rate) );
    }

    /** Felsenstein's (inverse) map function.
     *  This function converts genetic distance to recombination rate.
     *  @param dist  genetic distance.
     *  @param param This parameter represents the strength of chiasma interference.
     *              When param=1.0, this function is equivalent to the Haldane's map function,
     *              and when p=0.0, equivalent to the Kosambi's map function.
     *  @return recombination rate.
     *  @pre    0.0<=param<=1.0
     *  @post   0<=return value<0.5
     */    
    double Felsenstein_rate(double dist, double param)
    {
        return 1/2.0 * (exp(2*dist*(2-param))-1)/(exp(2*dist*(2-param))+1-param);
    }

    /** Felsenstein's map function. 
     *  This function converts recombination rate to genetic distance. 
     *  @param rate recombination rate.
     *  @param param This parameter represents the strength of chiasma interference.
     *              When param=1.0, this function is equivalent to the Haldane's map function,
     *              and when p=0.0, equivalent to the Kosambi's map function.
     *  @return genetic map distance.
     *  @pre    0.0<=param<=1.0, 0.0<=rate<0.5.
     *  @post   return value >=0
     */    
    double Felsenstein_distance(double rate, double param)
    {
        return 1/(2*(2-param))*log((1+2*rate*(1-param))/(1-2*rate));
    }

    /** Rao's generalized map function.
     *  This function converts recombination rate to genetic distance. 
     *  @param rate recombination rate.
     *  @param p    This parameter represents the strength of chiasma interference.
     *              When p=1.0, this function is equivalent to the Haldane's map function,
     *              when p=0.5, equivalent to the Kosambi's map function,
     *              and when p=0.25, equivalent to the Carter-Falconer's map function.
     *  @return genetic map distance.
     *  @pre    0.0<=p<=1.0, 0.0<=rate<0.5.
     *  @post   return value >= 0
     */
    double Rao_distance(double rate, double p)
    {
        double term1 = p*(2.0*p-1)*(1-4.0*p)*log(1-2.0*rate)+16*p*(p-1)*(2.0*p-1)*atan(2.0*rate);
        double term2 = 2.0*p*(1-p)*(8*p+2.0)*atanh(2.0*rate)+6*(1-p)*(1-2.0*p)*(1-4.0*p)*rate;

        return (term1+term2)/6.0;
    }

    /** Carter and Falconer's map function.
     *  This function converts recombination rate to genetic distance. 
     *  This function is suitable for mouse genetic maps.
     *  @param recombination rate
     *  @return genetic map distance.
     *  @pre    0<= rate < 0.5
     *  @post   return value >= 0
     */
    double Carter_distance(double rate)
    {
        return 1.0/4.0*(atan(2*rate) + atan(2*rate));
    }

    /** Sturt's (inverse) map function.
     *  This function converts genetic map distance to recombination rate. 
     *  @param dist map distance. The unit is Morgan.
     *  @param length of the chromosome. The unit is Morgan.
     *  @return recombination rate.
     *  @pre    0<= dist, dist < len
     *  @post   0<=return value<0.5
     */
    double Sturt_rate(double dist, double len)
    {
        1.0/2.0*(1 - (1-dist/len)*exp(-dist*(2*len-1)/len));
    }

    /** @} */
}
