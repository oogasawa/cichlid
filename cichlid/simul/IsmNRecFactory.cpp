/*
 * IsmNRecFactory.cpp : 
 * Time-stamp: <2002/06/20 15:41:41 oogasawa> 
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
#include <algorithm>
#include <cichlid/simul/InfiniteSiteModel.hpp>
#include <cichlid/simul/IsmNRec.hpp>
#include <cichlid/simul/IsmNRecFactory.hpp>


namespace CIC {

    InfiniteSiteModel* 
    IsmNRecFactory::
    getInstance(const string& id) {
        if ( to_ == 0.0 || lambda_ < 0.0 ) {
            UTILS::RecoverableException err(UTILS::Exception::RUNTIME, 
                                            __FILE__, __LINE__);
            err.addMessage("Parameters has not been specified yet.");
            err.addStatus("from_", UTILS::toString(from_));
            err.addStatus("to_", UTILS::toString(to_));
            err.addStatus("lambda_", UTILS::toString(lambda_));
            throw err;
        }
        IsmNRec* pChromR = new IsmNRec(id, this);
        return pChromR;
    }

}
