/* 
 * IsmNRecFactory.hpp : A factory class for the class InfiniteSiteChromR.
 * Time-stamp: <2002/06/20 17:13:55 oogasawa> 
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
#ifndef CICHLID_IsmNRecFactory_HPP
#define CICHLID_IsmNRecFactory_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/utils.hpp>
#include <cichlid/simul/GeneticElementFactory.hpp>
#include <cichlid/utils/RCPtr.hpp>

namespace CIC {
using namespace std;

class GeneticElement;

/** クラスInfiniteSiteChromRのファクトリークラス。
 * 
 */
class IsmNRecFactory : public GeneticElementFactory {

    double         from_;
    double         to_;
    double         lambda_;

public:
    /// Default constructor.
    IsmNRecFactory(void) 
        : from_(0.0), to_(0.0), lambda_(-1.0) {}

    /// Destructor.
    ~IsmNRecFactory(void) {
#ifndef CICHLID_RELEASE
        if (UTILS::DEBUG_DESTRUCTOR)
            DEBUG_OUT << " ~IsmNRecFactory ";
#endif
    }

    /// set the length of the chromosome. The unit of length is cM.
    void setChromosomeLength(double f, double t) { from_ = f; to_ = t; }

    /// set the length of the chromosome. The unit of length is cM.
    void setChromosomeLength(double len)         { from_ = 0.0; to_ = len; }

    /// set mutation rate. 
    /// Mutation rate is measured as expected number of new mutation 
    /// per generation, per unit length. 
    /// The unit length is 1cM. 
    void setMutationRate(double mu) {
        if ( getLength() <= 0.0 ) {
            UTILS::RecoverableException err(UTILS::Exception::RUNTIME, 
                                            __FILE__, __LINE__);
            err.addMessage("The length of the chromosome has not been specified yet.");
            err.addStatus("getLength()", UTILS::toString(getLength()));
            throw err;
        }
        
        lambda_ = mu * getLength();
    }

    double getRangeFrom(void) const {
        return from_;
    }

    double getRangeTo(void) const {
        return to_;
    }

    /// Lambda means mutation rate * length of chromosome.
    double getLambda(void) const {
        return lambda_;
    }

    double getLength(void) const {
        return to_ - from_;
    }

    InfiniteSiteModel* getInstance(const string& id);

    string asXML(unsigned int indent=0) const {
        string xml = UTILS::indent(indent);
        xml += "<chromosome-parameters type=\"infinite site chromosome\" ";
        xml += "range-from=\"";
        xml += UTILS::toString(from_);
        xml += "\" range-to=\"";
        xml += UTILS::toString(to_);
        xml += "\" mutation-rate =\"";
        xml += UTILS::toString(lambda_ / getLength());
        xml += "\" />";

        return xml;
    }


};

}

#endif
