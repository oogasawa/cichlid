/* 
 * exception.hpp : Definition of exception objects.
 * Time-stamp: <02/05/20 16:01:34 oogasawa> 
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

#ifndef CICHLID_EXCEPTION_HPP
#define CICHLID_EXCEPTION_HPP

#include <cstdio>
#include <map>
#include <string>
#include <cichlid/utils/defs.hpp>

namespace UTILS {

    using namespace std;
    using namespace CIC;

    typedef vector<vector<string> > StrArrayType;
    typedef unsigned int ErrorCodeType;

    class ErrorMessage {

        map<ErrorCodeType, string> message_;

    public:

        /// Constructor. Set error codes and their corresponding messages.
        ErrorMessage(void);

        void       addMessage(ErrorCodeType index, const string & msg);
        string     getMessage(ErrorCodeType index) const;
        size_type  nMessages(void) const;
    };


    ErrorMessage& theErrorMessages(void);

    class ErrorStatus {
        map<string, string> status_;

    public:
        ~ErrorStatus(void) {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~ErrorStatus";
#endif
        }

        void            addStatus(const string& var, const string& val);
        StrArrayType    getStatus(void) const;    
    };

    /**
     * 例外処理の純粋仮想クラス.
     * 具象クラスはRecoverableExceptionとFatalExceptionの二種類。
     * 例外の種類は、Exceptionクラスのstatic定数を用いて指定する。
     * 例外の種類はLOGIC(論理エラー), RUNTIME(実行時エラー)およびUNEXPECTEDの３種類ある。
     * 論理エラーは更に細分されており、ARGUMENT(invalid argument; 引数が不正), 
     * CAST(bad cast; 不可能なキャスト)の２種類からなる。
     * 実行時エラーも細分されており、OUT_OF_RANGE(計算結果が意味のある範囲を越えた)
     * OVERFLOW, UNDERFLOWおよびINCOMPATIBLE(型は合っているが、意味の上でこの操作が許されていない)の４種類からなる。
     *
     * @example:
     // 例外をthrowする場合。
     func(int arg)
     {
     if ( .. some condition ..)
     // 正常な動作
     else { // 不正な引数(invalid argument)という例外をthrowする。
     UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, 
     __FILE__, __LINE__);
     err.addStatus("The value of the argument", UTILS::toString(arg));
     throw err;
     }
     }
 
     // 例外をcatchする場合。
     // ...
     catch (UTILS::RecoverableException& err) {
     cerr << err.report(__FILE__, __LINE__, "where is this") << endl;
     }
     * 
     *
     */
    class Exception {

    public:
        static const ErrorCodeType LOGIC         = 0x10; // logic error.
        static const ErrorCodeType RUNTIME       = 0x20; // runtime error.
        static const ErrorCodeType UNEXPECTED    = 0xf0; // unexpected exception.
        static const ErrorCodeType ARGUMENT      = 0x11; // invalid argument.
        static const ErrorCodeType CAST          = 0x12; // bad cast.
        static const ErrorCodeType OUT_OF_RANGE  = 0x21; // out of range.
        static const ErrorCodeType OVERFLOW_ERR  = 0x22; // overflow.
        static const ErrorCodeType UNDERFLOW_ERR = 0x23; // underflow.
        static const ErrorCodeType INCOMPATIBLE  = 0x24; // incompatible objects.

        /// destructor.
        virtual ~Exception(void) {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                cerr << " ~Exception";
#endif
        }    

        /// 例外の種類を表すエラーコードを取得する.
        virtual ErrorCodeType getErrorCode(void) const = 0;

        /// Return a file name where the exception is thrown.
        virtual string        getFileName(void) const = 0;

        /// Return a line number where the exception is thrown.
        virtual int           getLine(void) const = 0;   

        /// エラーが起きたときの状況(パラメータの値)を返す。 
        virtual StrArrayType  getStatus(void) const = 0;

        /// エラーの原因などに関する付随的なメッセージを返す。
        virtual string        getMessage(void) const = 0;

        /** 例外を報告する。
         *  例外をcatchしたときに、例外がthrowされたときの状況をレポートするために使われる。
         */
        virtual string        report(void) const ;

        /** 例外を報告する。
         *  例外をcatchしたときに、例外がthrowされたときの状況と
         *  例外をcatchしたときの状況の両方をレポートする目的で用いられる。
         *  @param file 例外がcatchされたファイルの名前
         *  @param line 例外がcatchされた地点の行番号
         *  @param func 例外がcatchされた辞典の状況を表す付加的なメッセージ
         */
        virtual string        report(const string& file, int line, const string& msg="") const;
    
        /// Set additional error message.
        virtual void setMessage(const string& msg) = 0;
    
        /// Set status of error.
        virtual void addStatus(const string& var, const string& val) = 0;

        virtual void          addMessage(const string& msg) = 0;
    };

    ostream& 
    operator<<(ostream& dest, const Exception&  err);


    class FetalException : public Exception {

        ErrorCodeType       err_;
        ErrorStatus         status_;         
        string              file_;
        int                 line_;
        vector<string>      additionalMsg_;
    
    public:
        FetalException(ErrorCodeType code, const string& f, int l) 
            : err_(code), file_(f), line_(l) {}

        /// destructor.
        virtual ~FetalException(void) {
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~FetalException";
        }    
    
        virtual ErrorCodeType getErrorCode(void) const { return err_ ; }

        /// Return a file name where the exception is thrown.
        virtual string        getFileName(void) const  { return file_ ; }

        /// Return a line number where the exception is thrown.
        virtual int           getLine(void) const { return line_ ; }

        virtual string        getMessage(void) const;

        virtual StrArrayType  getStatus(void) const { return status_.getStatus(); }
    
        /// Set an error message.
        virtual void          setMessage(const string& msg);
    
        /// Set status of error.
        virtual void          addStatus(const string& var, const string& val) { status_.addStatus(var, val); }

        virtual void          addMessage(const string& msg) { additionalMsg_.push_back(msg); }

    };


    class RecoverableException : public Exception {

        ErrorCodeType       err_;
        ErrorStatus         status_;         
        string              file_;
        int                 line_;
        vector<string>      additionalMsg_;

    public:
        RecoverableException(const ErrorCodeType code, const string& f, int l) 
            : err_(code), file_(f), line_(l) {}

        /// destructor.
        virtual ~RecoverableException(void) {
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~RecoverableException";
        }    
    
        virtual ErrorCodeType getErrorCode(void) const { return err_ ; }

        /// Return a file name where the exception is thrown.
        virtual string        getFileName(void) const  { return file_ ; }

        /// Return a line number where the exception is thrown.
        virtual int           getLine(void) const { return line_ ; }

        virtual string        getMessage(void) const;

        virtual StrArrayType  getStatus(void) const { return status_.getStatus(); }
    
        /// Set an error message.
        virtual void          setMessage(const string& msg);

        virtual void          addMessage(const string& msg) { additionalMsg_.push_back(msg); }
    
        /// Set status of error.
        virtual void          addStatus(const string& var, const string& val) { status_.addStatus(var, val); }

    };



} // the end of namespace UTILS.


#endif
