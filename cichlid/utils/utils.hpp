/* 
 * utils.hpp : General utilities used by Cichlid.
 * Time-stamp: <2002/06/28 15:54:10 oogasawa> 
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


#ifndef CICHLID_UTILS_HPP
#define CICHLID_UTILS_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/exception.hpp>
//#include <xerces/util/XMLString.hpp>


namespace UTILS {

    // equality.
    bool   nearly_eq( const double& x1,         const double& x2,         const double a );
    bool   nearly_eq( const vector<double>& x1, const vector<double>& x2, const double a );
    bool   nearly_eq( const vector<double>& x1, const double& x2,         const double a );

    // string.
    string indent(unsigned int);

    // arithmetics.

    template<class T>
    T
    sum(const vector<T>& data)
    {
        T ret = 0;
        for (size_type i=0; i<data.size(); i++)
            ret += data[i];

        return ret;
    }

    template<class T>
    void
    product(vector<T>& dest, T val)
    {
        for (CIC::size_type i=0; i<dest.size(); i++)
            dest[i] *= val;
    }

    template<class T>
    void
    divide(vector<T>& dest, T val)
    {
        for (size_type i=0; i<dest.size(); i++)
            dest[i]/=val;
    }
    

    // type conversion.

    double toDouble(double d);
    double toDouble(const string& str);
    double toDouble(unsigned int  n);
    //double toDouble(const XMLCh*  unicode);

    int    toInt(const string& str);
    int    toInt(const char* str);
    int    toInt(char* str);

    unsigned int toUInt(double num);
    unsigned int toUInt(const string& str);

    template <class T>
    vector<unsigned int>
    toUInt(const vector<T>& op)
    {
        vector<unsigned int> ret;
        for (CIC::size_type i=0; i<op.size(); i++) 
            ret.push_back( toUInt(op[i]) );

        return ret;
    }



    string toString(int i);
    string toString(unsigned int i);
    string toString(double num);

    string toString(const string& str);

    template <class T>
    string toString(const vector<T>& nums)
    {
        string ret;

        if ( nums.size() > 0 )
            ret = toString( nums[0] );
        for (size_type i=1; i<nums.size(); i++) {
            ret += ", ";
            ret += toString(nums[i]);
        }

        return ret;
    }

    //string toString(const XMLCh* unicode);


    // manipulation of containers.
    template <class T>
    void 
    append(vector<T>& vec1, vector<T> vec2)
    {
        for (size_type i=0; i<vec2.size(); i++) 
            vec1.push_back(vec2[i]);
    }

    template <class T>
    string   toString(const vector<T>& array, const char* delim)
    {

        string ret;
        if (array.size() > 0) {
            ret = toString(array[0]);
            for (size_type i=1; i<array.size(); i++) {
                ret += delim;
                ret += toString(array[i]);
            }
        }

        return ret;
    }

    template <class T>
    ostream& operator<<(ostream& s, const vector<T>& vec)
    {
        s << "(";
        if ( vec.size() > 0 )
            s << vec[0];

        for (unsigned int i=1; i<vec.size(); i++) {
            s << ", " << vec[i];
        }

        s << ")";

        return s;
    }



    vector<bool>
    toBinaryVector(unsigned int);


    // manipulation of strings.
    void chomp(string& str);
    string chomp(const string& str);

}

#endif
