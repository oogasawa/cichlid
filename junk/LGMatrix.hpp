/* 
 * LGMatrix.hpp : A class of Transition Matrixes of
 *                  Lander-Green Algorithm.
 * Time-stamp: <02/05/20 16:05:04 oogasawa> 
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

#ifndef CICHLID_LGMatrix_HPP
#define CICHLID_LGMatrix_HPP

#include <cmath>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/TransitionMatrix.hpp>

namespace UTILS {

    using namespace std;

    /** A class of Transition Matrixes of Lander-Green Algorithm.
     *  It is assumed that there is no gender difference in recombination rates.
     */
    class LGMatrix : public TransitionMatrix {
    
        vector<double> recombRates_;
        size_type      nNonFounders_;
        size_type      nStates_;

    public:

        //    LGMatrix(void) : nStates_(0) {}

        /** Constructor.
         * @param rs recombination rates. Unit of them are not centi-Morgan, 
         *            but probability. (that is no-unit numbers.)
         * @param nf Number of non founders in the pedigree.
         */
        explicit LGMatrix(const vector<double>& rs, size_type nf) 
            : recombRates_(rs), nNonFounders_(nf) { nStates_ = toUInt( pow(2.0, (int)nf) ); }

        /// Destructor.
        virtual ~LGMatrix(void) {}

        /// This function returns the number of loci on the chromosome.
        size_type nLoci(void) const { return recombRates_.size(); }

        /// This function returns the number of hidden states at a loci.
        size_type nStates(void) const { return nStates_; }

        /** This function returns a transition probability
         *  from a state "i" to a state "j" at time "t".
         */
        virtual double getProb(index_type i, index_type j, time_type t) const;

        static size_type countDifference(const vector<bool>& v1, const vector<bool>& v2);
    };

}

#endif
