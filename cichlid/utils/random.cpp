
#include <algorithm>
#include <cichlid/utils/random.hpp>
#include <cichlid/utils/utils.hpp>


namespace UTILS{



    random& theRandomNumber(void)
    {
        static random THE_RANDOM_NUMBER_GENERATOR;
        return THE_RANDOM_NUMBER_GENERATOR;
    }

 /** \defgroup random random number generators
   *   
   * random number generators.
   * @{ 
   */

  /** set a seed of random number generator.*/
    void   
    set_seed(unsigned long int s) 
    {
        theRandomNumber().setSeed(s);
    }

  /** This function returns a random variate 
   *  from the flat (uniform) distribution from a to b. 
   *  \pre a < b.
   *  \post a <= return value < b, 
   *       and return value follows the uniform distribution.
   */
    double 
    rand_Flat(double a, double b) 
    {
        return gsl_ran_flat(theRandomNumber().getRNG(), a, b);
    }

  /** This function returns a random integer from 0 to n-1 inclusive.
   * \pre  0<n.
   * \post 0 <= return value <= n-1. 
   *       and return value follows the discrete uniform distribution.
   */
    unsigned int
    rand_N(unsigned int n)
    {
        return (unsigned int)gsl_rng_uniform_int(theRandomNumber().getRNG(), n);
    }

  /** This function returns either 0 or 1, 
   *    the result of a Bernoulli trial with probability p. 
   * \pre 0<= p <= 1
   * \post 戻り値が1となる確率はp、戻り値が0となる確率が1-p。
   */
    unsigned int 
    rand_Bernoulli(double p) 
    {
        return gsl_ran_bernoulli(theRandomNumber().getRNG(), p);
    }

  /** This function returns a random integer 
   * from the Poisson distribution with mean lambda.
   * \pre 0 <= lambda
   */
    unsigned int 
    rand_Poisson(double lambda) 
    {
        return gsl_ran_poisson(theRandomNumber().getRNG(), lambda);
    }


    /**
     * 引数freqsで指定された頻度分布に従い、袋から１要素をランダムに抽出する。
     * \pre freqsの全ての要素は0以上1以下で、全ての要素の総和は1.0
     * \post 戻り値がiとなる確率はfreq[i]。 ただしi>=freq.size()ならば確率は0
    */
    CIC::size_type
    pick_up(const vector<double>& freqs)
    {

        double r = rand_Flat(0.0, 1.0);
        double f;

        for (CIC::size_type i=0; i<freqs.size(); i++) 
            if (r < freqs[i])
                return i;
            else
                r -= freqs[i];
    
        // throw an exception.
        UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, __FILE__, __LINE__);
        err.addStatus("freqs", UTILS::toString(freqs));
        err.addStatus("r", UTILS::toString(r));
        err.addStatus("freqs.size()", UTILS::toString(freqs.size()));
        throw err;
            
    }



  /**This function files the vector<unsigned int> with k objects 
   * taken randomly from the n elemnts of the array [0..n-1]. 
   * The objects are sampled "without" replacement.
   *
   * \pre n >= k, n>=0, k>=0.
   * \post C(n, k)個の数の組み合わせのいずれが得られるかは等確率。
   */
    vector<unsigned int> choose(unsigned int n, unsigned int k)
    {
        unsigned int dest[k], array[n];
        vector<unsigned int> ret(k);
        for (size_type i=0; i<n; i++)
            array[i] = i;

        gsl_ran_choose(theRandomNumber().getRNG(), dest, k, 
                       array, n, sizeof(unsigned int));
        
        copy(dest, dest+k, ret.begin());
        return ret;
    }

  /**This function files the vector<unsigned int> with k objects 
   * taken randomly from the n elemnts of the array [0..n-1]. 
   * The objects are sampled "with" replacement.
   *
   * \post n^k個の数の組み合わせのいずれが得られるかは等確率。
   */
    vector<unsigned int> rand_sample(unsigned int n, unsigned int k)
    {
        unsigned int dest[k], array[n];
        vector<unsigned int> ret(k);
        for (size_type i=0; i<n; i++)
            array[i] = i;

        gsl_ran_sample(theRandomNumber().getRNG(), dest, k, 
                       array, n, sizeof(unsigned int));
        
        copy(dest, dest+k, ret.begin());
        return ret;
    }
  

  /** @} */

}
