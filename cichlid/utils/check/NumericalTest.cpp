
#include "NumericalTest.hpp"

void
NumericalTest::
test_Student_cdf(void)
{
    double v1[]  = {3.078, 6.314, 12.706, 31.821, 63.657};
    double v2[]  = {1.886, 2.920, 4.303, 6.965, 9.925};
    double v30[] = {1.310, 1.697, 2.042, 2.457, 2.750};

    vector<double> res1(5), res2(5), res30(5);
    for (CIC::size_type i=0; i<5; i++) {
        res1[i]  = UTILS::Student_cdf( v1[i],  1 );
        res2[i]  = UTILS::Student_cdf( v2[i],  2 );
        res30[i] = UTILS::Student_cdf( v30[i], 30 );
    }

    CPPUNIT_ASSERT( UTILS::nearly_eq(res1, res2,  0.01) );
    CPPUNIT_ASSERT( UTILS::nearly_eq(res1, res30, 0.01) );

}


void
NumericalTest::
test_Student_cdf2(void)
{
    const int SIZE = 5;
    double v1[]  = {3.078, 6.314, 12.706, 31.821, 63.657};
    double v2[]  = {1.886, 2.920, 4.303, 6.965, 9.925};
    double v30[] = {1.310, 1.697, 2.042, 2.457, 2.750};

    vector<double> res1(SIZE), res2(SIZE), res30(SIZE);
    for (CIC::size_type i=0; i<SIZE; i++) {
        res1[i]  = UTILS::Student_cdf( v1[i],  1 );
        res2[i]  = UTILS::Student_cdf( v2[i],  2 );
        res30[i] = UTILS::Student_cdf( v30[i], 30 );
    }

    vector<double> q1(SIZE), q2(SIZE), q30(SIZE);
    for (CIC::size_type i=0; i<SIZE; i++) {
        res1[i]  += UTILS::Student_cdf( (-1)*v1[i],  1 );
        res2[i]  += UTILS::Student_cdf( (-1)*v2[i],  2 );
        res30[i] += UTILS::Student_cdf( (-1)*v30[i], 30 );
    }    
    /*
    cout << res1 << " : "<< q1 << endl;
    cout << res2 << " : "<< q2 << endl;
    cout << res30 << " : "<< q30 << endl; 
    */
    string msg = "Student_cdf2: low accuracy: ";
    for (CIC::size_type i=0; i<SIZE; i++) {
        CPPUNIT_ASSERT( UTILS::nearly_eq( res1[i],  1.0, 0.01 ) );
        CPPUNIT_ASSERT( UTILS::nearly_eq( res2[i],  1.0, 0.01 ) );
        CPPUNIT_ASSERT( UTILS::nearly_eq( res30[i], 1.0, 0.01 ) );
    }

}


void
NumericalTest::
test_chisq_cdf(void)
{
    const int SIZE = 13;
    double v1[]  = {0.000157, 0.000628, 0.00393, 0.0158, 0.0642, 0.148, 
                    0.455, 1.074, 1.642, 2.706, 3.841, 5.412, 6.635};
    double v2[]  = {0.0201, 0.0404, 0.103, 0.211, 0.446, 0.713, 
                    1.386, 2.408, 3.219, 4.605, 5.991, 7.825, 9.210};
    double v30[] = {14.953, 16.306, 18.493, 20.599, 23.364, 25.508, 
                    29.336, 33.530, 36.250, 40.256, 43.773, 47.962, 50.892};

    vector<double> res1(SIZE), res2(SIZE), res30(SIZE);
    for (CIC::size_type i=0; i<SIZE; i++) {
        res1[i]  = UTILS::chisq_cdf( v1[i],  1 );
        res2[i]  = UTILS::chisq_cdf( v2[i],  2 );
        res30[i] = UTILS::chisq_cdf( v30[i], 30 );
    }
    /*
    cout << "\n";
    cout << res1 << endl;
    cout << res2 << endl;
    cout << res30 << endl;
    */
    CPPUNIT_ASSERT( UTILS::nearly_eq(res1, res2,  0.01) );
    CPPUNIT_ASSERT( UTILS::nearly_eq(res1, res30, 0.01) );

}


