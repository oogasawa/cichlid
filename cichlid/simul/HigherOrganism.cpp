/* 
 * HigherOrganism.cpp : 
 * Time-stamp: <02/07/15 17:20:48 oogasawa> 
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

#include <cichlid/utils/defs.hpp>
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/utils.hpp>
#include <cichlid/simul/GeneticElement.hpp>
#include <cichlid/simul/HigherOrganism.hpp>
#include <cichlid/simul/Identifiers.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {


    /**
     * This function constructs an individual from two gametes by copulation. 
     * (Copulation is also called fertilization.) 
     * you had better to set its gender explicitly. 
     * @param name    An identifier of newly constructed object.
     * @param pMat  An object that represents an egg.
     * @param pPat  An object that represents a  sperm.
     * @post  pMat and pPat are copied deeply.
     */
    HigherOrganism::
    HigherOrganism(const string& name, 
                   const HigherOrganism* pMat, const HigherOrganism* pPat) 
    {
        if (pMat != 0 && pPat != 0 && pMat->nLinkageGroups() == pPat->nLinkageGroups()) {
            orgName_ = name;

            SimpleOrganism* pSO = 0;
            for (size_type i=0; i<pMat->nLinkageGroups(); i++) {
                pSO = new SimpleOrganism("", pMat->elements_[i], pPat->elements_[i]);
                elements_.push_back(dynamic_cast<SimpleOrganism*>(pSO->copy())); // deep copy.
            }
            delete pSO;
        }
        else {
            UTILS::RecoverableException err(UTILS::Exception::INCOMPATIBLE, __FILE__, __LINE__);
            err.setMessage("gametes are not compatible.");
            throw err;
        }
    }

    /** The copy constructor. 
     * GeneticElement objects posessed by the object rhs, are copied deeply. 
     */
    HigherOrganism::
    HigherOrganism(const HigherOrganism& rhs)
    {
        orgName_ = rhs.orgName_;
        for (CIC::size_type i=0; i<rhs.nLinkageGroups(); i++)
            elements_.push_back( dynamic_cast<SimpleOrganism*>(rhs.elements_[i]->copy()) ); // deep copy.
    }

    /// Constructor.
    /// pMat and pPat are deeply copies.
    HigherOrganism::
    HigherOrganism(const string& name, const GeneticElement* pMat, const GeneticElement* pPat) 
    {
        orgName_ = name;
        SimpleOrganism* pSO = new SimpleOrganism("", pMat, pPat);
        elements_.push_back(pSO);
    }


    /**
     * Destructor.
     * All of the GeneticElement objects those are posessed by 'this' object are deallocated.
     */
    HigherOrganism::
    ~HigherOrganism(void)
    {
#ifndef CICHLID_RELEASE
        if (DEBUG_DESTRUCTOR)
            DEBUG_OUT << " ~HigherOrganism(" << getName() << ")";
#endif
        for (CIC::size_type i=0; i <elements_.size(); i++)
            delete elements_[i];
    }

    /**
     * This function frees all the GeneticElement objects those are posessed by 'this' object.
     */
    void
    HigherOrganism::
    clear(void)
    {
        try {
            for (CIC::size_type i=0; i <elements_.size(); i++)
                delete elements_[i];
            orgName_ = "";
            elements_.clear();
        }
        catch (UTILS::RecoverableException& err) {
            cerr << err.report(__FILE__, __LINE__, "clear") << endl;
            throw;
        }
    }


    GeneticElement* 
    HigherOrganism::
    getGeneticElement(index_type orig, index_type lg) const
    {
        return elements_[lg]->getGeneticElement(orig);
    }


    /** Returns a genetic element object. shallow copy.
     * @param orig origin of chromatids. When the object is diploid, 
     *             this argument should be the constants MATERNAL or PATERNAL.
     * @param name   The ElementName of the GeneticElement object, you want.
     * @return     A pointer to a GeneticElement object.
     *             If the GeneticElement object is not in the HigherOrganism object,
     *             null pointer is returned.
     * @pre   0 <= orig < getNuclearPhase(). 
     */
    GeneticElement* 
    HigherOrganism::
    getGeneticElement(index_type orig, const string& name) const
    {

        GeneticElement* pGE = 0; 
        for (size_type i=0; i<nLinkageGroups(); i++) {
            pGE = elements_[i]->getGeneticElement(orig, name);
            if (pGE != 0)
                return pGE; // shallow copy.
        }

        return 0; // not found.
    }



    /**
     *  The assignment operator.
     *  GeneticElement objects posessed by the object rhs, are copied deeply. 
     */
    HigherOrganism&
    HigherOrganism::
    operator=(const HigherOrganism& rhs)
    {
        if (&rhs != this) {

            clear();

            orgName_ = rhs.orgName_;
            for (CIC::size_type i=0; i<rhs.elements_.size(); i++)
                elements_.push_back( dynamic_cast<SimpleOrganism*>(rhs.elements_[i]->copy()) );
        }        
        return *this;
    }


    size_type
    HigherOrganism::
    nLinkageGroups(void) const 
    {
        return elements_.size();
    }

    size_type
    HigherOrganism::
    getNuclearPhase(void) const
    {
        if (elements_.size() > 0)
            return elements_[0]->getNuclearPhase();
        else
            return 0;
    }

    Organism*
    HigherOrganism::
    copy(void) const
    {
        HigherOrganism* pRet = new HigherOrganism( orgName_ );

        for (CIC::size_type i=0; i<getNuclearPhase(); i++) 
            pRet->elements_.push_back( dynamic_cast<SimpleOrganism*>(elements_[i]->copy()) );   // deep copy.

        return pRet;
    }


    void
    HigherOrganism::
    mutate(void)
    {
        for (CIC::size_type i=0; i<nLinkageGroups(); i++) 
            elements_[i]->mutate(); 
    }

//     void
//     HigherOrganism::
//     addGeneticElement(GeneticElement* pGE)
//     {
//         nucleus_.push_back(pGE);
//     }

    void
    HigherOrganism::
    _addLinkageGroup(SimpleOrganism* pSO)
    {
        elements_.push_back(pSO);
    }

    void
    HigherOrganism::
    addGeneticElement(index_type org, index_type lg,
                       GeneticElement* pGE)
    {
        if (lg < nLinkageGroups()) {
            elements_.resize(lg);
        }
        elements_[lg]->setGeneticElement(org, pGE);
    }
    

    /// 減数分裂。
    /*
      - GCC 2.95.xではコンパイラのバグによりswitch文を使うとわけの分からないコンパイルエラーが出る。
      したがってここでは敢えてif .. else if ..の構文で書いている。
      - この関数から戻った後は、二次元配列nucElemsの指し先のオブジェクトはpGameteの指し先のオブジェクトによって所有される。
      したがってこの関数の中では明示的に解放したりしない。また、setGeneticElementの行はshallow copyでよい。
      nucElemsのデストラクタはnucElemsが保持しているポインタ変数だけを消去する。
    */
    Organism*
    HigherOrganism::
    meiosis(void) const
    {
        HigherOrganism* pGamete = new HigherOrganism("");
        for (size_type i=0; i<nLinkageGroups(); i++) {
            pGamete->_addLinkageGroup( dynamic_cast<SimpleOrganism*>(elements_[i]->meiosis() ) ); // deep copy.
        }
        return pGamete;
    }

    
    /** copulateすなわち(配偶子)合体を行う。接合ともいう。戻り値は新しいオブジェクトへのポインタ。
     * オブジェクトはdeep copyされる。
     * @param pOrg  HigherOrganismオブジェクトへのポインタ。
     * @param name    接合した結果の個体のid.
     * @return 接合した結果、できた個体オブジェクトへのポインタ。
     * @pre  pOrgは(他のOrganismオブジェクトではなく)HigherOrganismオブジェクトへのポインタであること。
     * 
     *  例: pChild = pMother->copulate(pFather->meiosis(), "son");
     */
    Organism*  
    HigherOrganism::
    copulate(Organism* pOrg, const string& name)
    {
        HigherOrganism* pO = dynamic_cast<HigherOrganism*>(pOrg);
        HigherOrganism* pChild = new HigherOrganism(name);
        Organism* pC =0;
        for (size_type i=0; i<nLinkageGroups(); i++) {
            pC = elements_[i]->copulate(pO->elements_[i], name);
            pChild->_addLinkageGroup(dynamic_cast<SimpleOrganism*>(pC));
        }

        return pChild;
    }

}

