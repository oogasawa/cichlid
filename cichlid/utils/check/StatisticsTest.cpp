
#include "StatisticsTest.hpp"

/*
struct student_params
{
    double df;
    double thr;
};

double Student(double x, void* params)
{
    struct student_params* p = (struct student_params*)params;
    return t_cdf((int)p->df, x) - (1- p->thr);
}


double uniform_func(double x, void* param)
{
    
    struct student_params* p = (struct student_params*)param;
    return 1.0;
}

*/

void
StatisticsTest::
test_set_interval1() 
{
    struct CIC_IMPL::cdf_params param = { 2, 0.05 };
    gsl_function F;
    F.function = &CIC_IMPL::Student;
    F.params   = &param;
    string  msg = "The range does not clip the root.: ";

    vector<double> v = CIC_IMPL::set_interval(F, -3.0, -1.0);
//     msg += UTILS::toString(v[0]);
//     msg += ", ";
//     msg += UTILS::toString(v[1]);
    CPPUNIT_ASSERT( ((v[0] < 2.920 && v[1] > 2.920) ||  (v[1] < 2.920 && v[0] > 2.920))); 
    
}

void
StatisticsTest::
test_set_interval2() 
{
    struct CIC_IMPL::cdf_params param = { 2, 0.05 };
    gsl_function F;
    F.function = &CIC_IMPL::Student;
    F.params   = &param;
    //    string  msg = "The range does not clip the root.";

    vector<double> v = CIC_IMPL::set_interval(F);
    CPPUNIT_ASSERT( ((v[0] < 2.920 && v[1] > 2.920) ||  (v[1] < 2.920 && v[0] > 2.920))); 
    
}

/*
void
StatisticsTest::
test_set_interval3() 
{
    struct student_params param = { 2.0, 0.05 };
    gsl_function F;
    F.function = &uniform_func;
    F.params   = &param;
    string  msg = "Interval finding should be failed.";

    vector<double> v = CIC_IMPL::set_interval(F, 100.0, -2.0);
    msg += "(";
    msg += UTILS::toString(v[0]);
    msg += ", ";
    msg += UTILS::toString(v[1]);
    msg += ")";
    CPPUNIT_ASSERT( (v[0] == 0.0 && v[1] == 0.0), msg); 
    
}

void
StatisticsTest::
test_set_interval4() 
{
    struct student_params param = { 2.0, 0.05 };
    gsl_function F;
    F.function = &uniform_func;
    F.params   = &param;
    string  msg = "Interval finding should be failed.";

    vector<double> v = CIC_IMPL::set_interval(F);
    msg += "(";
    msg += UTILS::toString(v[0]);
    msg += ", ";
    msg += UTILS::toString(v[1]);
    msg += ")";
    CPPUNIT_ASSERT( (v[0] == 0.0 && v[1] == 0.0), msg); 
    
}
*/


void
StatisticsTest::
test_Student()
{
    const int SIZE = 5;
    vector<double> p1( SIZE ), p2( SIZE ), x( SIZE );
    p1[0] = 0.10; p1[1] = 0.05; p1[2] = 0.025; p1[3] = 0.01; p1[4] = 0.005;

    for (CIC::size_type k = 0; k<30; k++) {

        T->set_degree_of_freedom( k+1 );

        for (CIC::size_type i=0; i<p1.size(); i++) {
            x[i] = T->threshold( p1[i] );
        }
        
        for (CIC::size_type i=0; i<x.size(); i++) {
            p2[i] = T->P_value( x[i] );
        }
        
        CPPUNIT_ASSERT( UTILS::nearly_eq(p1, p2, 0.01) );
    }
    
}

void
StatisticsTest::
test_chisq()
{
    const int SIZE = 2;
    const int DF_MAX = 5;
    vector<double> p( DF_MAX ), x( DF_MAX );
    double prob = 0.05;

    vector<double> ans1( DF_MAX ), ans2( DF_MAX );
    ans1[0] = 3.841;     ans2[0] = 6.635;
    ans1[1] = 5.991;     ans2[1] = 9.210;
    ans1[2] = 7.815;     ans2[2] = 11.345;
    ans1[3] = 9.488;     ans2[3] = 13.277;
    ans1[4] = 11.070;    ans2[4] = 15.086;


    for (CIC::size_type k=0; k<DF_MAX; k++) {
        chi->set_degree_of_freedom( k+1 );
    
        x[k] = chi->threshold( prob );
        CPPUNIT_ASSERT( UTILS::nearly_eq(ans1[k], x[k], 0.01));
    }

    for (CIC::size_type k=0; k<DF_MAX; k++) {
        chi->set_degree_of_freedom( k+1 );
    
        p[k] = chi->P_value( x[k] );
        //        cout << p[k] << endl;
        CPPUNIT_ASSERT( UTILS::nearly_eq(prob, p[k], 0.01) );
    }

    prob = 0.01;
    //
    for (CIC::size_type k=0; k<DF_MAX; k++) {
        chi->set_degree_of_freedom( k+1 );
    
        x[k] = chi->threshold( prob );
        //        cout << x[k] << endl;
        CPPUNIT_ASSERT( UTILS::nearly_eq( ans2[k], x[k], 0.01) );
    }  
 

    for (CIC::size_type k=0; k<DF_MAX; k++) {
        chi->set_degree_of_freedom( k+1 );
    
        p[k] = chi->P_value( x[k] );
        //        cout << p[k] << endl;
        CPPUNIT_ASSERT( UTILS::nearly_eq( prob, p[k], 0.01) );
    }

}


