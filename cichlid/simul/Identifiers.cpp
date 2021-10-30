/* 
 * Identifiers.cpp : Manipulation of identifiers of genes, and linkage groups.
 * Time-stamp: <02/07/15 15:23:58 oogasawa> 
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

#include <cichlid/utils/exception.hpp>
#include <cichlid/simul/Identifiers.hpp>

namespace CIC {

    index_type
    Identifiers::
    addName(const string& id)
    {
        vector<string>::const_iterator itr;
        size_type i=0;
        for (itr = identifiers_.begin(); itr != identifiers_.end(); itr++, i++)
            if ( *itr == id )
                return i;

        identifiers_.push_back( id );
        return this->size() - 1;
    }

    string
    Identifiers::
    getName(index_type index) const
    {
        return identifiers_[index];
    }


    index_type
    Identifiers::
    getIndex(const string& id) const
    {
        vector<string>::const_iterator itr;
        size_type i=0;
        for (itr = identifiers_.begin(); itr != identifiers_.end(); itr++, i++)
            if ( *itr == id )
                return i;

        // throw an exception.
        UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, __FILE__, __LINE__);
        err.addStatus("identifier", id);
        throw err;
    }


    Identifiers&
    theElementNames(void)
    {
        static Identifiers THE_ELEMENT_Names;
        return THE_ELEMENT_Names;
    }


//     Identifiers&
//     theOrganismNames(void)
//     {
//         static Identifiers THE_ORGANISM_Names;
//         return THE_ORGANISM_Names;
//     }




}
