/*
 * utils.hpp : Utility classes.
 * Time-stamp: <2002/06/28 16:03:48 oogasawa>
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

#include <cmath>
#include <cstdio>
#include <cichlid/utils/utils.hpp>

namespace UTILS {

    using namespace std;
    using namespace CIC;

    string
    indent(const unsigned int n)
    {
        string ret;
        for (unsigned int i=0; i<n; i++) {
            ret += " ";
        }
        return ret;
    }

    bool 
    nearly_eq( const double& x1, const double& x2, const double a )
    {
        double t = fabs(a);
        if ( x1 > (x2 + t) || x1 < (x2 - t) ) 
            return false;
        else
            return true;
    }


    bool nearly_eq( const vector<double>& x1, const vector<double>& x2, const double a )
    {
        double t = fabs(a);
        if ( x1.size() != x2.size() ) 
            return false;
        else 
            for (size_type i=0; i<x1.size(); i++) 
                if ( x1[i] > (x2[i] + t) || x1[i] < (x2[i] - t) ) 
                    return false;
        
        return true;
    }

    bool nearly_eq( const vector<double>& x1, const double x2, const double a )
    {
        double t = fabs(a);
        for (size_type i=0; i<x1.size(); i++) 
            if ( x1[i] > (x2 + t) || x1[i] < (x2 - t) ) 
                return false;
        
        return true;
    }


    /** \defgroup conversion Type conversion
     *
     * @{
     */

    int
    toInt(char* str)
    {
        return atoi(str);
    }

    int
    toInt(const char* str)
    {
        return atoi(str);
    }

    int
    toInt(const string& str)
    {
        return atoi(str.c_str());
    }


    /** 小数点以下の切捨てによりdouble型をunsigned int型に変換。
     */
    unsigned int
    toUInt(double num)
    {
        if (num > 0)
            return (unsigned int)floor(num);
        else
            return (unsigned int)ceil(num);
    }


    unsigned int
    toUInt(const string& str)
    {
        return (unsigned int)toInt(str);
    }


    string 
    toString(int i)
    {
        char str[16];
        sprintf(str, "%d", i);

        return str;
    }

    string
    toString(unsigned int i)
    {
        char str[16];
        sprintf(str, "%d", i);

        return str;
    }

    string
    toString(double num)
    {
        char str[64];
        sprintf(str, "%5.4f", num);

        return str;
    }

    string
    toString(const string& str)
    {
        return str;
    }

    /*
      string
      toString(const vector<double>& nums)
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


    */
    double toDouble(double d)
    {
        return d;
    }

    double toDouble(const string& str)
    {
   
        char* endptr;
        double ret = strtod(str.c_str(), &endptr);
        if (*endptr != 0) {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT,
                                            __FILE__, __LINE__);
            err.addStatus("argument", str);
            throw err;
        }
        
        return ret;
    
    }

    double toDouble(unsigned int n)
    {
        return (double)n;
    }



    /**
     * This function convert a value of unsigned int to a binary vector.
     * For example, the number '6' is converted to the vector vec. 
     *    vec[0] = 0, vec[1] = 1, vec[2] = 1.
     */
    vector<bool>
    toBinaryVector(unsigned int num)
    {
        vector<bool> ret;
        while (num > 0) {
            if ( num%2==1 )
                ret.push_back(true);
            else
                ret.push_back(false);
            num /= 2;
        }
    
        return ret;
    }


    // XMLCh* toXMLCh(const char* str)
    // {
    //     return XMLString::transcode(str);
    // }

    /** @} */


    void
    chomp(string& str)
    {
        size_type len  = str.length();
        size_type r    = str.rfind("\n", len);
        if (r == len-1) {
            str = str.substr(0, len-1);
        }
    }

    string
    chomp(const string& str)
    {
        string ret;
        size_type len  = str.length();
        size_type r    = str.rfind("\n", len);
        if (r == len-1)
            ret = str.substr(0, len-1);
        else
            ret = str;
        return ret;
    }
}
