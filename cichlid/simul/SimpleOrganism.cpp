/* 
 * SimpleOrganism.cpp : 
 * Time-stamp: <02/07/15 17:20:10 oogasawa> 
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
#include <cichlid/simul/SimpleOrganism.hpp>
#include <cichlid/simul/Identifiers.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {


    /**
     * This function constructs an individual from two gametes by copulation. 
     * (Copulation is also called fertilization.) 
     * you had better to set its gender explicitly. 
     * @param id    An identifier of newly constructed object.
     * @param pMat  An object that represents an egg.
     * @param pPat  An object that represents a  sperm.
     * @post  pMat and pPat are copied deeply.
     */
    SimpleOrganism::
    SimpleOrganism(const string& id, 
                   const SimpleOrganism* pMat, const SimpleOrganism* pPat) 
    {
        if (pMat != 0 && pPat != 0) {
            orgName_ = id;

            for (CIC::size_type i=0; i<pMat->getNuclearPhase(); i++)
                nucleus_.push_back( pMat->getGeneticElement(i)->copy() );
            for (CIC::size_type i=0; i<pPat->getNuclearPhase(); i++)
                nucleus_.push_back( pPat->getGeneticElement(i)->copy() );
            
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
    SimpleOrganism::
    SimpleOrganism(const SimpleOrganism& rhs)
    {
        orgName_ = rhs.orgName_;
        for (CIC::size_type i=0; i<rhs.nucleus_.size(); i++)
            nucleus_.push_back( rhs.nucleus_[i]->copy() );
    }

    /// Constructor.
    /// pMat and pPat are deeply copies.
    SimpleOrganism::
    SimpleOrganism(const string& id, const GeneticElement* pMat, const GeneticElement* pPat) 
    {
        orgName_ = id;
        nucleus_.push_back(pMat->copy());
        nucleus_.push_back(pPat->copy());
    }


    /**
     * Destructor.
     * All of the GeneticElement objects those are posessed by 'this' object are deallocated.
     */
    SimpleOrganism::
    ~SimpleOrganism(void)
    {
#ifndef CICHLID_RELEASE
        if (DEBUG_DESTRUCTOR)
            DEBUG_OUT << " ~SimpleOrganism(" << getName() << ")";
#endif
        for (CIC::size_type i=0; i <nucleus_.size(); i++)
            delete nucleus_[i];
    }

    /**
     * This function frees all the GeneticElement objects those are posessed by 'this' object.
     */
    void
    SimpleOrganism::
    clear(void)
    {
        try {
            for (CIC::size_type i=0; i <nucleus_.size(); i++)
                delete nucleus_[i];

            nucleus_.clear();
        }
        catch (UTILS::RecoverableException& err) {
            cerr << err.report(__FILE__, __LINE__, "clear") << endl;
            throw;
        }
    }

    /// Returns a genetic element object.
    /// shallow copy.
    GeneticElement* 
    SimpleOrganism::
    getGeneticElement(index_type orig) const
    {
        if (orig >= getNuclearPhase() ) {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT,
                                            __FILE__, __LINE__);
            err.addStatus("orig", toString(orig));
            err.addStatus("nuclear phase",  toString(getNuclearPhase()));
            err.addStatus("linkage groups", toString(nLinkageGroups()));
            throw err;
        }
        
        return nucleus_[orig]; // shallow copy.
    }

    /// Returns a genetic element object.
    /// shallow copy.
    GeneticElement* 
    SimpleOrganism::
    getGeneticElement(index_type orig, const string& name) const
    {
        if (orig >= getNuclearPhase() ) {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT,
                                            __FILE__, __LINE__);
            err.addStatus("orig", toString(orig));
            err.addStatus("nuclear phase",  toString(getNuclearPhase()));
            err.addStatus("linkage groups", toString(nLinkageGroups()));
            throw err;
        }
        
        return nucleus_[orig]->searchGeneticElement(name); // shallow copy.
        
    }



    /**
     *  The assignment operator.
     *  GeneticElement objects posessed by the object rhs, are copied deeply. 
     */
    SimpleOrganism&
    SimpleOrganism::
    operator=(const SimpleOrganism& rhs)
    {
        if (&rhs != this) {

            clear();

            orgName_ = rhs.orgName_;
            for (CIC::size_type i=0; i<rhs.nucleus_.size(); i++)
                nucleus_.push_back( rhs.nucleus_[i]->copy() );
        }        
        return *this;
    }


    size_type
    SimpleOrganism::
    nLinkageGroups(void) const 
    {
        if (getNuclearPhase() >  0) 
            return 1;
        else
            return 0;
    }

    /*
    string
    SimpleOrganism::
    asXML(unsigned int indent=0) const
    {
        string ret;

        ret = UTILS::indent(indent);
        ret += "<organism Name=\"";
        ret += getName();
        ret += "\" nuclear_phase=\"";
        ret += UTILS::toString(getNuclearPhase());
        ret += "\">\n";

        if (getNuclearPhase()==0 || nLinkageGroups()==0) {
            UTILS::RecoverableException err(UTILS::Exception::RUNTIME, 
                                            __FILE__, __LINE__);
            err.addStatus("Name", getName());
            err.addStatus("nuclear phase", toString(getNuclearPhase()));
            err.addStatus("linkage groups", toString(nLinkageGroups()));
            throw err;
        }
#ifndef RELEASE
        UTILS::PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("Name", getName());
        dbg.addStatus("nuclear phase", toString(getNuclearPhase()));
        dbg.addStatus("linkage groups", toString(nLinkageGroups()));
        dbg.print();
#endif
        for (size_type i=0; i<getNuclearPhase(); i++)
            for (size_type j=0; j<nLinkageGroups(); j++) {
                ret += getGeneticElement(i)->asXML(indent+INDENT_WIDTH);
                ret += "\n";
            }

        ret += UTILS::indent(indent);
        ret += "</organism>";
    
        return ret;
    }


    string
    SimpleOrganism::
    asXML(const vector<index_type>& excludes,
          unsigned int indent=0) const
    {
        string ret;

        ret = UTILS::indent(indent);
        ret += "<organism Name=\"";
        ret += getName();
        ret += "\" nuclear_phase=\"";
        ret += UTILS::toString(getNuclearPhase());
        ret += "\">\n";

        if (getNuclearPhase()==0 || nLinkageGroups()==0) {
            UTILS::RecoverableException err(UTILS::Exception::RUNTIME, 
                                            __FILE__, __LINE__);
            err.addStatus("Name", getName());
            err.addStatus("nuclear phase", toString(getNuclearPhase()));
            err.addStatus("linkage groups", toString(nLinkageGroups()));
            throw err;
        }
#ifndef RELEASE
        UTILS::PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("Name", getName());
        dbg.addStatus("nuclear phase", toString(getNuclearPhase()));
        dbg.addStatus("linkage groups", toString(nLinkageGroups()));
        dbg.print();
#endif
        for (size_type i=0; i<getNuclearPhase(); i++)
            for (size_type j=0; j<nLinkageGroups(); j++) {
                ret += getGeneticElement(i)->asXML(excludes, indent+INDENT_WIDTH);
                ret += "\n";
            }

        ret += UTILS::indent(indent);
        ret += "</organism>";
    
        return ret;
    }
    */

    Organism*
    SimpleOrganism::
    copy(void) const
    {
        SimpleOrganism* pRet = new SimpleOrganism( orgName_ );

        for (CIC::size_type i=0; i<getNuclearPhase(); i++) 
            pRet->nucleus_.push_back( nucleus_[i]->copy() );   // deep copy.

        return pRet;
    }


    void
    SimpleOrganism::
    mutate(void)
    {

        for (CIC::size_type i=0; i<getNuclearPhase(); i++) 
            nucleus_[i]->mutate(); 

    }

    /** Add an object of GeneticElement.
     *  shallow copy.
     */ 
    void
    SimpleOrganism::
    addGeneticElement(GeneticElement* pGE)
    {
        nucleus_.push_back(pGE); // shallow copy.
    }
    
    void
    SimpleOrganism::
    setGeneticElement(const index_type& org, GeneticElement* pGE)
    {
        if ( org > nucleus_.size())
            nucleus_.resize(org);

        nucleus_[org] = pGE; // shallow copy.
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
    SimpleOrganism::
    meiosis(void) const
    {
        size_type phase = getNuclearPhase();

        if ( phase == 2 ) {

            GeneticElement* pGE1 = nucleus_[0]->recombinate(nucleus_[1]); // deep copy.
            SimpleOrganism* pGamete = new SimpleOrganism("");
            pGamete->addGeneticElement(pGE1); // shallow copy.

            return pGamete;
        }
        else  {
            return 0; // Null pointer is returned.
        }
    
    }

    
    /** copulateすなわち(配偶子)合体を行う。接合ともいう。戻り値は新しいオブジェクトへのポインタ。
     * オブジェクトはdeep copyされる。
     * @param pOrg  SimpleOrganismオブジェクトへのポインタ。
     * @param name    接合した結果の個体の名前.
     * @return 接合した結果、できた個体オブジェクトへのポインタ。
     * @pre  pOrgは(他のOrganismオブジェクトではなく)SimpleOrganismオブジェクトへのポインタであること。
     * 
     *  例: pChild = pMother->copulate(pFather->meiosis(), "son");
     */
    Organism*  
    SimpleOrganism::
    copulate(Organism* pOrg, const string& name="")
    {
        SimpleOrganism* pSO = dynamic_cast<SimpleOrganism*>(pOrg);
        if (pSO == 0) {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, 
                                            __FILE__, __LINE__);
            err.addMessage("May be, the argument pOrg is not belongs to the class SimpleOrganism.");
            throw err;
        }
        
        SimpleOrganism* pChild = new SimpleOrganism(name);

        for (CIC::size_type i=0; i<getNuclearPhase(); i++)
            pChild->nucleus_.push_back( getGeneticElement(i)->copy() );

        for (CIC::size_type i=0; i<pSO->getNuclearPhase(); i++)
            pChild->nucleus_.push_back( pSO->getGeneticElement(i)->copy() );

        return pChild;
    }

}

