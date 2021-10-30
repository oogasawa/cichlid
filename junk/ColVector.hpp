/* 
 * ColVector.hpp : A class of column vector.
 * Time-stamp: <02/05/20 16:11:28 oogasawa> 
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

#ifndef CICHLID_ColVector_HPP
#define CICHLID_ColVector_HPP

#include <map>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/utils.hpp>
#include <cichlid/utils/Array2D.hpp>
#include <cichlid/utils/Matrix.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace UTILS {

    using namespace std;
    using namespace CIC;

    template <class T>
    class ColVector : public Matrix<T> {

    public:
        /// Default constructor.
        ColVector(void) {}

        /** Constructor. 
         * @param rsize Number of rows.
         * @param csize Number of columns.
         */
        ColVector(const size_type size) {
            resize(size);
        }

        /// Copy constructor.
        ColVector(const ColVector<T>& rhs) {
            (*this) = rhs;
        }

        /// Destructor.
        virtual ~ColVector(void) {}


        ColVector<T>& operator=(const Matrix<T>& m) {
            if ( this != &m && m.nColumns() == 1 ) {
                this->clear();
                this->resize(m.nRows());
                for (size_type i=0; i<m.nRows(); i++)
                    this->at(i) = m.at(i, 0);

                return *this;
            }
            else {
                UTILS::RecoverableException err(UTILS::Exception::INCOMPATIBLE,
                                                __FILE__, __LINE__);
                err.addStatus("m.nRows()", UTILS::toString(m.nRows()));
                err.addStatus("m.nColumns()", UTILS::toString(m.nColumns()));
            }
        }

        /** 
         *  行列中のr行c列の位置に要素valをセットする。
         *  行列の行の大きさがrより小さかったり、行列の列の大きさがcより小さかった場合には、
         *  行列の大きさが自動的に変更される。
         */
        void    addElement(const size_type r, const size_type c, const T& val) 
        {

            if ( c >= 1 ) {
                UTILS::RecoverableException err(UTILS::Exception::ARGUMENT,
                                                __FILE__, __LINE__);
            } 

            if ( r >= nRows() )
                resize(r+1);

            vector<size_type> index(2);
            index[0] = r;
            index[1] = 0;
            entity_[index] = val;
        }

        /// addElement(r, c)と同義
        void    set(const size_type r, const size_type c, const T& val) { addElement(r, c, val); }

        /** 行列の要素へのアクセス.
         *  行列中のr行c列の要素を返す。
         *  引数で指定された要素が存在しなかった場合、行列の拡張は行われず、例外を送出する。
         *  @param r アクセスしたい要素の行番号。
         *  @param c 要素の列番号。
         *  @note  行番号、列番号とも0から始まる整数である。
         *  @exception RecoverableException(ARGUMENT) 引数の値が行列の大きさを越えている。
         */
        T&       at(const size_type r, const size_type c)       { 
            if (r < nRows() && c == 0) {
                vector<size_type> index(2);
                index[0] = r;
                index[1] = c;
                map<vector<size_type>, T>::iterator itr = entity_.find(index);
                if ( itr != entity_.end() )
                    return (*itr).second;
                else {
                    vector<size_type> index(2);
                    index[0] = r;
                    index[1] = c;
                    map<vector<size_type>, T>::value_type val(index, defaultValue_);
                
                    return entity_.insert(val).first->second;
                    //                return (res.first)->second;
                }
            } 
            else {
                UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, __FILE__, __LINE__);
                err.addStatus("row", UTILS::toString(r));
                err.addStatus("col", UTILS::toString(c));
                throw err;
            }
        }

        /** 行列の要素へのアクセス.
         *  行列中のr行c列の要素を返す。
         *  引数で指定された要素が存在しなかった場合、行列の拡張は行われず、例外を送出する。
         *  @param r アクセスしたい要素の行番号。
         *  @param c 要素の列番号。
         *  @note  行番号、列番号とも0から始まる整数である。
         *  @exception RecoverableException(ARGUMENT) 引数の値が行列の大きさを越えている。
         */
        const T& at(const size_type r, const size_type c) const  { 
            if (r < nRows() && c == 0) {
                vector<size_type> index(2);
                index[0] = r;
                index[1] = c;
                map<vector<size_type>, T>::const_iterator itr = entity_.find(index);
                if ( itr != entity_.end() )
                    return (*itr).second;
                else {
                    return defaultValue_;
                }
            } 
            else {
                UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, __FILE__, __LINE__);
                err.addStatus("row", UTILS::toString(r));
                err.addStatus("col", UTILS::toString(c));
                throw err;
            }
        } 

        T& at(const size_type i) {
            return this->at(i, 0);
        }

        const T& at(const size_type i) const {
            return this->at(i, 0);
        }

        void resize(const size_type r) {
            this->resize(r, (size_type)1);
        }
    
        ColVector<T> operator+=(const ColVector<T>& m)  {
            for (size_type i=0; i<nRows(); i++)
                at(i, 0) += r;
        }

        ColVector<T> operator*=(double r) {
            for (size_type i=0; i<nRows(); i++)
                at(i, 0) *= r;
        }

    };


    template<class T>
    ColVector<T>
    operator+(const ColVector<T>& m1, const ColVector<T>& m2)
    {
        if (m1.nRows() == m2.nRows()) {
            ColVector<T> ret(m1.nColumns());
            for (size_type i=0; j<m2.nRows(); i++)
                ret.at(i, 0) = m1.at(i,0) + m2.at(i, 0);
        }
        else {
            UTILS::RecoverableException err(UTILS::Exception::INCOMPATIBLE, 
                                            __FILE__, __LINE__);
            err.addStatus("m1.nColumns", UTILS::toString( m1.nColumns() ));
            err.addStatus("m2.nColumns", UTILS::toString( m2.nColumns() ));
            err.setMessage("Sizes of operand matrixes are not equal.");
            throw err;
        }
        return ret;
    }


    template <class T>
    ColVector<T>
    operator*(const double r, const ColVector<T>& m2)
    {
        ColVector<T> ret;
        ret = m2;
        ret *= r;

        return ret;
    }

}

#endif
