/* 
 * Array2D.hpp : A class of a two dimensional array.
 * Time-stamp: <02/06/03 16:04:24 oogasawa> 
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

#ifndef CICHLID_Array2D_HPP
#define CICHLID_Array2D_HPP

#include <map>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/utils.hpp>

using namespace std;
using namespace CIC;

namespace UTILS {

    /** 二次元配列クラス。
        二次元配列の行番号および列番号は、(C言語の伝統に従い)0から始まる。
    */
    template <class T>
    class Array2D {

    protected:

        size_type   nRows_;
        size_type   nCols_;

        T  defaultValue_;            // デフォルトの値

    public:
        map<vector<index_type>, T> data_;

        /** Default constructor.
         *  サイズ0の行列オブジェクトを生成する。
         */
        Array2D(void) : nRows_(0), nCols_(0) {}

        /** Constructor.
         * rows行cols列の２次元行列を生成する。
         * 生成直後の行列の要素の値は何も保証しない。(ゴミの値となる。)
         */
        Array2D(size_type rows, size_type cols) :
            nRows_(rows), nCols_(cols) // 行数、列数を記憶する。
        {}

        /// destructor.
        virtual ~Array2D(void) { 
#ifndef RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << "~Array2D";
#endif
            clear(); 
        }

        /// 行列内の全ての要素の値を引数の値valにする。
        virtual void       init(const T& val) {
            data_.clear();
            defaultValue_ = val;
        }

        /// 行列をデフォルトコンストラクタが呼ばれた直後と同じ状態にする。
        virtual void     clear(void) {
            data_.clear();
            nRows_ = 0;
            nCols_ = 0;
        }

        /** 
         *  行列中のr行c列の位置に要素valをセットする。
         *  行列の行の大きさがrより小さかったり、行列の列の大きさがcより小さかった場合には、
         *  行列の大きさが自動的に変更される。
         */
        virtual void    addElement(const size_type r, const size_type c, const T& val) 
        {
            if ( r >= nRows() )
                resize(r+1, nColumns());

            if ( c >= nColumns() )
                resize(nRows(), c+1);

            vector<size_type> index(2);
            index[0] = r;
            index[1] = c;
            data_[index] = val;
        }

        /// addElement(r, c)と同義
        virtual void    set(const size_type r, const size_type c, const T& val) { addElement(r, c, val); }

        /** 行列の要素へのアクセス.
         *  行列中のr行c列の要素を返す。
         *  引数で指定された要素が存在しなかった場合、行列の拡張は行われず、例外を送出する。
         *  @param r アクセスしたい要素の行番号。
         *  @param c 要素の列番号。
         *  @note  行番号、列番号とも0から始まる整数である。
         *  @exception RecoverableException(ARGUMENT) 引数の値が行列の大きさを越えている。
         */
        virtual T&       at(const size_type r, const size_type c)       { 
            if (r < nRows() && c < nColumns()) {
                vector<size_type> index(2);
                index[0] = r;
                index[1] = c;
                map<vector<size_type>, T>::iterator itr = data_.find(index);
                if ( itr != data_.end() )
                    return (*itr).second;
                else {
                    vector<size_type> index(2);
                    index[0] = r;
                    index[1] = c;
                    map<vector<size_type>, T>::value_type val(index, defaultValue_);
                
                    return data_.insert(val).first->second;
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
        virtual const T& at(const size_type r, const size_type c) const  { 
            if (r < nRows() && c < nColumns()) {
                vector<size_type> index(2);
                index[0] = r;
                index[1] = c;
                map<vector<size_type>, T>::const_iterator itr = data_.find(index);
                if ( itr != data_.end() )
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

        /// 行数を返す。
        virtual size_type nRows(void) const { return nRows_;}

        /// 列数を返す。
        virtual size_type nColumns(void) const { return nCols_; }

        /// 要素の総数を返す。
        virtual size_type size(void) const { return nRows()*nColumns(); }

        /** 行列の大きさを変更する.
         *  以前あった値は、そのまま保持される。
         *  例えば１行１列の行列の要素(0, 0)の値が0であり、１行２列の行列にresizeされた場合、
         *  要素(0,0)の値は相変わらず0であることが保証される。
         */
        virtual void resize(const size_type r, const size_type c) {
            nRows_ = r;
            nCols_ = c;

            // はみ出たデータを消去する。
            map<vector<size_type>, T>::iterator p;
            for (p=data_.begin(); p!=data_.end(); p++) {
                if ( ((*p).first)[0] >= r  ||  ((*p).first)[1] >= c )
                    data_.erase(p);
            }
        }

        /** 行列のデータをXML形式で返す.
         * @return 行列のXML形式のデータをstring型で返す。行列のサイズが0のときは、空文字列が返される。
         * @note   行列の要素は、UTILS::toString()関数により文字列に変換可能でなければならない。
         */
        virtual string asXML(void) const {
            string ret;
            try {
            
                if ( nRows() == 0 || nColumns() == 0)
                    return ret;
            
                for (size_type i=0; i<nRows(); i++) {
                    for (size_type j=0; j<nColumns(); j++) {
                        ret += "<cell row=";
                        ret += UTILS::toString(i);
                        ret += " column=";
                        ret += UTILS::toString(j);
                        ret += ">\n";
                        ret += UTILS::toString( at(i, j) );
                        ret += "\n";
                        ret += "</cell>\n";
                    }
                }
                return ret;
            
            }
            catch (UTILS::RecoverableException& err) {
                cerr << err;
                throw;
            }
        }

    };

}

template <class T>
ostream& operator<<(ostream& dest, const UTILS::Array2D<T>& source)
{
    dest << source.asXML;
    return dest;
}



#endif
