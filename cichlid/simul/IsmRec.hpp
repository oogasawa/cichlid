/* 
 * IsmRec.hpp : A class of genetic element for infinite site model.
 * Time-stamp: <02/07/15 16:00:20 oogasawa> 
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

#ifndef CICHLID_IsmRec_HPP
#define CICHLID_IsmRec_HPP

#include <cmath>
#include <string>
#include <vector>
#include <cichlid/utils/random.hpp>
#include <cichlid/simul/InfiniteSiteModel.hpp>
#include <cichlid/simul/Identifiers.hpp>
#include <cichlid/simul/IsmRecFactory.hpp>


namespace CIC {

    using namespace std;
    using namespace UTILS;

    /** 
     * Infinite Site Modelに従う1本の染色体を表すクラス。
     * 各locusはbi-allelicであると仮定される。
     * GeneticElementの間の距離はセントロメアを原点とした遺伝地図距離で計られる。
     * 単位はセンチモルガン。
     * 
     */
    class IsmRec : public InfiniteSiteModel {
    protected:

        index_type     elemIndex_;
        set<double>    entity_;

        const IsmRecFactory* pFactory_;

    public:
        /// Default constructor.
        IsmRec(void) : pFactory_(0) {} // do nothing.

        /// constructor.
        IsmRec( const string& name, const IsmRecFactory* pf )
            : elemIndex_( theElementNames().addName(name) ), pFactory_(pf) {}

        // constructor (for testing.)
        IsmRec( const string& name, const IsmRecFactory* pf, 
                           const set<double>& sites )
            : elemIndex_( theElementNames().addName(name) ), pFactory_(pf)
        {
            entity_ = sites;
        }
    

        /// Destructor.
        virtual ~IsmRec(void);

        virtual void             clear(void);

        virtual GeneticElement*  copy(void) const;
        virtual void             mutate(void);
        virtual GeneticElement*  recombinate(GeneticElement* pGE) const;

        virtual string           asXML(unsigned int indent=0) const;
        //     virtual string           asXML(const vector<index_type>& excludes,
        //                                    unsigned int indent=0) const;


        virtual string           getName(void) const { return theElementNames().getName(elemIndex_); }
        virtual index_type       getIndex(void) const { return elemIndex_; }
        double getLambda(void) const ;
        double getRangeFrom(void) const ;
        double getRangeTo(void) const ;
        double getLength(void) const { return fabs(getRangeFrom() - getRangeTo()); }

        unsigned int countMismatch(const IsmRec* pC2) const;

        set<double> getSites(void) const {
            return entity_;
        }

        set<double> getSites(double f, double t) const;
        void        setSites(const set<double>& sites) {
            entity_ = sites;
        }
        void        addSites(const set<double>& sites) {
            entity_.insert(sites.begin(), sites.end());
        }

        virtual double getSite(index_type i) const;

        virtual size_type nSites(void) const;



//         /** この染色体が引数で指定されたサイトを持っているか
//             (指定されたサイトが変異しているかどうか)をビットベクトルの形でかえす。
//          */
//         unsigned int hasSites(const vector<double>& sites) const;
        
//         /** この染色体が引数で指定されたサイトを持っているか
//             (指定されたサイトが変異しているかどうか)をビットベクトルの形でかえす。
//          */
//         unsigned int hasSites(double s1, double s2) const;

        bool hasSite(double s1) const;

        virtual void setName(const string& name) { elemIndex_ = theElementNames().addName(name);}

    };






} // The end of the namespace. 

#endif
