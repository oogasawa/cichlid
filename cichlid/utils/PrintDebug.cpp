/* 
 * PrintDebug.cpp : A class used for print debug.
 * Time-stamp: <02/06/05 13:20:30 oogasawa> 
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

#include <map>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/utils.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace UTILS {

    using namespace std;

    /*********************
     *   class Status    *
     *********************/

    void
    Status::
    addStatus(const string& var, const string& val)
    {
        pair<string, string> tmp("", "");
        tmp.first = var;
        tmp.second = val;
        status_.push_back(tmp);
    }

    string
    Status::
    getTitle(size_type i) const
    {
        return status_[i].first;
    }

    string
    Status::
    getValue(size_type i) const
    {
        return status_[i].second;
    }

    size_type
    Status::
    size(void) const
    {
        return status_.size();
    }

    /**********************
     *  class PrintDebug  *
     **********************/

    void
    PrintDebug::
    print(void) const
    {

        if (PRINT_DEBUG) {
            DEBUG_OUT << "\nPRINT DEBUG MESSAGE at ";
            DEBUG_OUT << file_ << ":" << line_ << endl;
            DEBUG_OUT << getMessage();
        
            for (size_type i=0; i<status_.size(); i++) {
                DEBUG_OUT << "    " << status_.getTitle(i) 
                          << " = " << status_.getValue(i) << endl;
            }
        }
    }



    string
    PrintDebug::
    getMessage(void) const
    {
        string ret;
        for (size_type i=0; i<additionalMsg_.size(); i++) {
            ret += additionalMsg_[i];
            ret += "\n";
        }
        return ret;
    }

    void 
    PrintDebug::
    setMessage(const string& msg)
    {
        additionalMsg_.resize(1);
        additionalMsg_[0] = msg;
    }


    void
    PrintDebug::
    clear(void)
    {
        status_.clear();         
        additionalMsg_.clear();
        file_="";
        line_=0;
    }

    void
    PrintDebug::
    reset(const string& file, int line)
    {
        clear();
        file_ = file;
        line_ = line;
    }

}

