/* 
 * StableGene.cpp : 
 * Time-stamp: <2002/06/09 14:32:03 oogasawa> 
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
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/random.hpp>
#include <cichlid/simul/StableGene.hpp>


namespace CIC {


    GeneticElement*
    StableGene::
    copy(void) const
    {
        StableGene* pGene = new StableGene(elemIndex_, alleleIndex_);
        return pGene;
    }


}
