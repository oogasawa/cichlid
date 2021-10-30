
#include <vector>
#include <cichlid/cichlid_utils.hpp>
#include "RandomTest.hpp"


/* 引数に関する境界条件テスト */
void
RandomTest::
testChoose0(void)
{
  vector<unsigned int> choosed;

  /*空集合からの抽出*/
  choosed = UTILS::choose(0, 0);
  CPPUNIT_ASSERT(choosed.size() == 0);

  /* 0個の要素の抽出 */
  choosed = UTILS::choose(1, 0);
  CPPUNIT_ASSERT(choosed.size() == 0);
}

// /* 取りだされたサンプルの頻度をテスト */
// void
// RandomTest::
// testChoose_F()
// {
//   const unsigned int REPS = 1000;
//   for (unsigned int i=0; i<REPS; i++) {
//     choosed = UTILS::choose(3,2);
//     observed[choosed]++;
//   }


// }


void
RandomTest::
testPoisson05(void)
{

    const double LAMBDA = 0.5;

    const unsigned int REP = 100000;
    const unsigned int RANGE = 5;
    vector<unsigned int> distrib(RANGE, 0);
    unsigned int val;
    for (CIC::size_type i=0; i<REP; i++) {
        
        val = UTILS::rand_Poisson(LAMBDA);
        if (val < RANGE)
            distrib[val]++;
    }

    string msg = "May be, Poisson member function does not follow the Poisson distribution.\n";
    string data;
    double res, ans;
    for (CIC::size_type i=0; i<RANGE; i++) {
        ans = UTILS::Poisson(i, LAMBDA);
        res = (double)distrib[i]/(double)REP;
//         data = "result: ";
//         data += UTILS::toString(res);
//         data += "\nanswer: ";
//         data += UTILS::toString(ans);
        CPPUNIT_ASSERT( UTILS::nearly_eq(ans, res, 0.005) );
        //        cout << i << ": " << ans << " : " << res << endl;
    }
}

void
RandomTest::
testPoisson10(void)
{

    const double LAMBDA = 10.0;

    const unsigned int REP = 10000;
    const unsigned int RANGE = 21;
    vector<unsigned int> distrib(RANGE, 0);
    unsigned int val;
    for (CIC::size_type i=0; i<REP; i++) {
        
        val = UTILS::rand_Poisson(LAMBDA);
        if (val < RANGE)
            distrib[val]++;
    }

    string msg = "May be, Poisson member function does not follow the Poisson distribution.\n";
    string data;
    double res, ans;
    for (CIC::size_type i=0; i<RANGE; i++) {
        ans = UTILS::Poisson(i, LAMBDA);
        res = (double)distrib[i]/(double)REP;
//         data = "result: ";
//         data += UTILS::toString(res);
//         data = "\nanswer: ";
//         data += UTILS::toString(ans);
        CPPUNIT_ASSERT( UTILS::nearly_eq(ans, res, 0.01));
    }
}



void
RandomTest::
testBernoulli(void)
{

    const double P = 0.5;

    const unsigned int REP = 10000;
    const unsigned int RANGE = 2;
    vector<unsigned int> distrib(RANGE, 0);
    unsigned int val;
    for (CIC::size_type i=0; i<REP; i++) {        
        val = UTILS::rand_Bernoulli(P);
        if (val < RANGE)
            distrib[val]++;
    }

    string msg = "May be, Bernoulli member function does not follow the Bernoulli distribution.\n";
    string data;
    double res, ans;
    for (CIC::size_type i=0; i<RANGE; i++) {
        ans = P;
        res = (double)distrib[i]/(double)REP;
//         data = "result: ";
//         data += UTILS::toString(res);
//         data = "\nanswer: ";
//         data += UTILS::toString(ans);
        CPPUNIT_ASSERT( UTILS::nearly_eq(ans, res, 0.02));
    }
}



void
RandomTest::
testPickUp(void)
{
    const double REP=10000.0;
    vector<double> freq(4);
    vector<double> result(4, 0);
    CIC::size_type c;
    freq[0] = 0.1; freq[1] = 0.2; freq[2] = 0.3; freq[3] = 0.4; 

    for (CIC::size_type i=0; i<REP; i++) {
        c = UTILS::pick_up(freq);
        result[c]++;
    }



    // Goodness of fit test.
    UTILS::product(freq, REP);
    double t = UTILS::chi2_goodness_of_fit(result, freq);
    UTILS::chisq chi;
    chi.set_degree_of_freedom( freq.size() - 1 );
    double p_val = chi.P_value(t);

    //    cout << result << endl;
    //    cout << p_val << flush;

}


void
RandomTest::
testRandN(void)
{
    unsigned int a;
    unsigned int count=0;
    unsigned int REP=1000;
    for (CIC::size_type i=0; i<REP; i++) {
        a = UTILS::rand_N(2);
        if ( a == 0 )
            count++;
    }

    //    cout << count << endl;
    CPPUNIT_ASSERT(UTILS::nearly_eq((double)count/(double)REP, 0.5, 0.05));    
}


void
RandomTest::
testRandN2(void)
{
    unsigned int a;
    unsigned int count=0;
    unsigned int REP=1000;
    for (CIC::size_type i=0; i<REP; i++) {
        a = UTILS::rand_N(3);
        if ( a == 0 )
            count++;
    }

    //    cout << count << endl;
    CPPUNIT_ASSERT(UTILS::nearly_eq((double)count/(double)REP, 1.0/3.0, 0.05));    
}



//    /* 1個の要素からなる母集団から1個の標本を非復元抽出する。 */
//  void
//  RandomTest::
//  testNRSampling1(void)
//  {
//      vector<CIC::size_type> res = UTILS::NRSampling(1, 1);
//      CPPUNIT_ASSERT(res.size() == 1);
//      CPPUNIT_ASSERT(res[0] == 0);
//  }

//  /* 100個の要素からなる母集団から標本を2個非復元抽出する。 */
//  void
//  RandomTest::
//  testNRSampling2(void)
//  {
//      vector<CIC::size_type> res = UTILS::NRSampling(100, 2);

//      CPPUNIT_ASSERT(res.size() == 2);
//  }


//  void
//  RandomTest::
//  testNRSampling3(void)
//  {
//      vector<CIC::size_type> res = UTILS::NRSampling(100, 2);
//      res.insert(res.end(), UTILS::NRSampling(100, 2));

//      CPPUNIT_ASSERT(res.size() == 2);
//  }
//  */    
