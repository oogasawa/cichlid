/* 
 * Matrix.hpp : A class of a two dimensional array.
 * Time-stamp: <02/05/20 16:15:46 oogasawa> 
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

#ifndef CICHLID_Matrix_HPP
#define CICHLID_Matrix_HPP

#include <map>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/utils.hpp>
#include <cichlid/utils/Array2D.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace UTILS {

    using namespace std;
    using namespace CIC;



    /**
     *  Matrix template class for linear algebra.
     */
    template <class T>
    class Matrix : public Array2D<T> {

    public:
        /// Default constructor.
        Matrix(void) {}

        /** Constructor. 
         * @param rsize Number of rows.
         * @param csize Number of columns.
         */
        Matrix(const size_type rsize, const size_type csize) {
            resize(rsize, csize);
        }

        /// Copy constructor.
        Matrix(const Matrix<T>& rhs) {
            (*this) = rhs;
        }

        /// Destructor.
        virtual ~Matrix(void) {}
    
        Matrix<T> operator+=(const Matrix<T>& m)  {
            for (size_type i=0; i<nRows(); i++)
                for (size_type j=0; j<nColumns(); j++)
                    at(i, j) += r;
        }

        Matrix<T> operator*=(double r) {
            for (size_type i=0; i<nRows(); i++)
                for (size_type j=0; j<nColumns(); j++)
                    at(i, j) *= r;
        }

    };


    template<class T>
    Matrix<T>
    operator+(const Matrix<T>& m1, const Matrix<T>& m2)
    {
        if (m1.nRows() == m2.nRows() && m1.nColumns() == m2.nColumns()) {
            Matrix<T> ret(m1.nRows(), m1.nColumns());
            for (size_type i=0; i<m1.nRows(); i++)
                for (size_type j=0; j<m2.nColumns(); j++)
                    ret.at(i, j) = m1.at(i, j) + m2.at(i, j);
        }
        else {
            UTILS::RecoverableException err(UTILS::Exception::INCOMPATIBLE, 
                                            __FILE__, __LINE__);
            err.addStatus("m1.nRows", UTILS::toString( m1.nRows() ));
            err.addStatus("m1.nColumns", UTILS::toString( m1.nColumns() ));
            err.addStatus("m2.nRows", UTILS::toString( m2.nRows() ));
            err.addStatus("m2.nColumns", UTILS::toString( m2.nColumns() ));
            err.setMessage("Sizes of operand matrixes are not equal.");
            throw err;
        }
        return ret;
    }


    template <class T>
    Matrix<T>
    operator*(const double r, const Matrix<T>& m2)
    {
        Matrix<T> ret(m2.nRows(), m2.nColumns());
    
        for (size_type i=0; i<m2.nRows(); i++)
            for (size_type j=0; j<m2.nColumns(); j++)
                ret.at(i, j) = r * m2.at(i, j);

        return ret;
    }

    template <class T>
    Matrix<T>
    operator*(const Matrix<T>& m1, const Matrix<T>& m2)
    {

        if (m1.nColumns() == m2.nRows()) {
            Matrix<T> ret(m1.nRows(), m2.nColumns());
            size_type num = m1.nColumns();

            for (size_type i=0; i<m1.nRows(); i++)
                for (size_type j=0; j<m2.nColumns(); j++) {
                    ret.at(i, j) = m1.at(i, 0) * m2.at(0, j);
#ifndef CICHLID_RELEASE
                    UTILS::PrintDebug dbg(__FILE__, __LINE__);
                    dbg.addStatus("i", UTILS::toString(i));
                    dbg.addStatus("j", UTILS::toString(j));
                    dbg.addStatus("ret", ret.asXML());
                    dbg.addStatus("m1",  m1.asXML());
                    dbg.addStatus("m2",  m2.asXML());
                    dbg.print();
#endif
                    for (size_type k=1; k<num; k++) {
                        ret.at(i, j) += m1.at(i, k) * m2.at(k, j);

#ifndef CICHLID_RELEASE
                        dbg.reset(__FILE__, __LINE__);
                        dbg.addStatus("i", UTILS::toString(i));
                        dbg.addStatus("j", UTILS::toString(j));
                        dbg.addStatus("ret", ret.asXML());
                        dbg.addStatus("m1",  m1.asXML());
                        dbg.addStatus("m2",  m2.asXML());
                        dbg.print();
#endif
                    }
                }
            return ret;
        }
        else {
            UTILS::RecoverableException err(UTILS::Exception::INCOMPATIBLE, 
                                            __FILE__, __LINE__);
            err.addStatus("m1.nRows", UTILS::toString( m1.nRows() ));
            err.addStatus("m1.nColumns", UTILS::toString( m1.nColumns() ));
            err.addStatus("m2.nRows", UTILS::toString( m2.nRows() ));
            err.addStatus("m2.nColumns", UTILS::toString( m2.nColumns() ));
            err.setMessage("Sizes of operand matrixes are not equal.");
            throw err;
        }

    }

}
#endif
