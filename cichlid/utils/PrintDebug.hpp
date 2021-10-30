/* 
 * PrintDebug.hpp : A class used for print debug.
 * Time-stamp: <02/06/04 12:09:14 oogasawa> 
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

#ifndef CICHLID_PrintDebug_HPP
#define CICHLID_PrintDebug_HPP

#include <cstdio>
#include <map>
#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/exception.hpp>

namespace UTILS {

    using namespace std;
    using namespace CIC;

    class Status {
        vector<pair<string, string> > status_;

    public:

        ~Status(void) {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~Status";
#endif
        }
        void      clear(void) { status_.clear(); }
        void      addStatus(const string& var, const string& val);
        string    getTitle(size_type i) const;
        string    getValue(size_type i) const;
        size_type size(void) const;
    };

    /** This class manipulates debugging information and messages.
     * Print debug messages can be seen if and only if UTILS::PRINT_DEBUG flg is true. 
     * @example
     * #ifndef CICHLID_RELEASE
     *    //    UTILS::PRINT_DEBUG=true;
     *   UTILS::PrintDebug dbg(__FILE__, __LINE__);
     *   dbg.addStatus("ans", ans.asXML());
     *   dbg.print();
     *   //    UTILS::PRINT_DEBUG=false;
     *
     */
    class PrintDebug {

        Status          status_;         
        vector<string>  additionalMsg_;
        string          file_;
        int             line_;

    public:
        /// constructor.
        PrintDebug(const string& f, int l) : file_(f), line_(l) {}

        /// destructor.
        ~PrintDebug(void) {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~PrintDebug";
#endif
        }    
    

        string        getFileName(void) const  { return file_ ; }

        int           getLine(void) const { return line_ ; }

        string        getMessage(void) const;
    
        /// Set an error message.
        void          setMessage(const string& msg);

        ///
        void          addMessage(const string& msg) { additionalMsg_.push_back(msg); }
    
        /// Set status of error.
        void          addStatus(const string& var, const string& val) { status_.addStatus(var, val); }

        /// This function prints out the messages and the status to DEBUG_OUT stream.
        void           print(void) const;

        void           clear(void);

        /// This object method clear previous messages, 
        /// and reset the position where the print debug message is generated.
        void           reset(const string& file, int line);
    };




}


#endif
