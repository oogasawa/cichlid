/* 
 * SimpleOrganism.hpp : A class for SimpleOrganism.
 * Time-stamp: <02/07/15 17:20:28 oogasawa> 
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

#ifndef CICHLID_SimpleOrganism_HPP
#define CICHLID_SimpleOrganism_HPP

#include <string>
#include <vector>
#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/Array2D.hpp>
//#include <cichlid/GeneticElement.hpp>
#include <cichlid/simul/Identifiers.hpp>
#include <cichlid/simul/Organism.hpp>


#ifdef CICHLID_UNIT_TEST
class SimpleOrganismTest;
#endif


namespace CIC {
    using namespace std;
    using namespace UTILS;

    class GeneticElement;


    /**
     * 連鎖群を1つしか持たないようなOrganismのクラス。
     */
    class SimpleOrganism : public Organism {

    protected:
        string                    orgName_;
        vector<GeneticElement*>   nucleus_;

    public:
        /// Constructor.
        explicit SimpleOrganism(const string& name) 
            : orgName_(name) { }

        /// Constructor.
        /// pMat and pPat are deeply copies.
        SimpleOrganism(const string& name, const GeneticElement* pMat, const GeneticElement* pPat) ;

        /// Constructor. Deep copied.
        SimpleOrganism(const string& name, const SimpleOrganism* pMat, const SimpleOrganism* pPat);

        /// Copy constructor.
        SimpleOrganism(const SimpleOrganism& rhs);

        virtual ~SimpleOrganism(void);

        virtual SimpleOrganism& operator=(const SimpleOrganism& op);

        virtual void         clear(void);

        /// This function allocates memory for a SimpleOrganism object, and returns a pointer to it.
        virtual Organism*  copy(void) const;

        /// This function mutate 'this' object.
        virtual void         mutate(void);


//         /**  
//          * This function allocates memory for a new SimpleOrganism object, 
//          * copy 'this' object to the new object and mutate the new object.
//          *   @return A pointer to a new object. 
//          */
//         virtual Organism*  replicate(void) const
//         {
//             Organism* pInd = this->copy();
//             pInd->mutate();
//             return pInd;
//         }


        // /減数分裂。交叉がおこる。突然変異はおこらない。
        ///戻り値は新しいオブジェクトへのポインタ。
        virtual Organism*   meiosis(void) const;

//         virtual string       asXML(unsigned int indent=0) const;

//         virtual string       asXML(const vector<index_type>& excludes,
//                                    unsigned int indent=0) const;


        /// 核相の値を返す。
        virtual size_type     getNuclearPhase(void)  const { return nucleus_.size(); }

        /// 連鎖群の数を返す。
        virtual size_type     nLinkageGroups(void)   const;

        /// 個体の識別子を返す。
        virtual string        getName(void) const { return orgName_;}

        virtual void          setName(const string& name) { orgName_ = name; }


        /** 指定されたGeneticElementへのポインタを返す。
         *  @param chromatid  染色分体の番号。0から始まる通し番号で表される。
         *  @param lgIdx      GeneticElementオブジェクトのインデックス。
         *  @pre   chromatid, lgIdxの値に意味があること。個体が持っていない染色分体番号を指定したり、
         *                    個体が持っていないGeneticElementのインデックスを指定してはならない。
         */
        virtual GeneticElement* getGeneticElement(index_type chromatid) const;

        
        virtual GeneticElement* getGeneticElement(index_type orig, const string& name) const;


        /** 指定されたGeneticElementへのポインタを返す。
         *  SimpleOrganismクラスでは、lgIdxの値は無視される。
         */        
        virtual GeneticElement* getGeneticElement(index_type chrom, index_type lgIdx) const
        {
            return getGeneticElement(chrom);
        }


        /** GeneticElementをSimpleOrganismに加える。
         *  GeneticElementオブジェクトはshallow copyされる。
         */
        void addGeneticElement(GeneticElement* pGE);

        void setGeneticElement(const index_type& org, GeneticElement* pGE);

        /// (配偶子)合体。接合とも言う。戻り値は新しいオブジェクトへのポインタ。
        ///  オブジェクトはshallow copyされる。
        ///  例: pChild = copulate(pMother->meiosis(), pFather->meiosis());
        virtual Organism*  copulate(Organism* pOrg, const string& name);

    };


}

#endif
