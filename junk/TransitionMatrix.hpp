/* 
 * TransitionMatrix.hpp : A class of Transition Matrixes of
 *                     Markov Model and Hidden Markov Model.
 * Time-stamp: <02/05/20 16:07:57 oogasawa> 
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

#ifndef CICHLID_TransitionMatrix_HPP
#define CICHLID_TransitionMatrix_HPP

#include <cichlid/utils/defs.hpp>

namespace UTILS {

    /** A proxy class of Transition Matrixes of
     *  Markov Model and Hidden Markov Model.
     * 
     */
    class TransitionMatrix {
    public:
        typedef unsigned int index_type;
        typedef unsigned int size_type;
        typedef unsigned int time_type;


        virtual ~TransitionMatrix(void) {}

        /** This function returns a transition probability
         *  from a state "i" to a state "j" at time "t".
         */
        virtual double getProb(index_type i, index_type j, time_type t) const = 0;

    };

}

#endif
