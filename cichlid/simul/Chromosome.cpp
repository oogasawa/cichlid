/* 
 * Chromosome.cpp : A chromosome class.
 * Time-stamp: <02/07/15 17:32:25 oogasawa> 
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
#include <cichlid/simul/Chromosome.hpp>
#include <cichlid/simul/ChromosomeFactory.hpp>


namespace CIC {

    void
    Chromosome::
    addElement(GeneticElement* pGE)
    {
        loci_.push_back( pGE->copy() ); // deep copy.
        //    loci_.push_back( pGE ); // shallow copy.
    }


    GeneticElement*
    Chromosome::
    getElement(index_type locIndex) const
    {
        if (locIndex < nLoci())
            return loci_[locIndex];
        else {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, __FILE__, __LINE__);
            err.addStatus("Locus Index", UTILS::toString(locIndex));
            throw err;
        }
    }

    void
    Chromosome::
    clear(void)
    {
        GeneticElement* pGE = 0;
        for (size_type i=0; i<loci_.size(); i++) {
            delete loci_[i];
        }
        loci_.clear();
    }

    Chromosome::
    ~Chromosome(void)
    {
#ifndef CICHLID_RELEASE
        if (DEBUG_DESTRUCTOR)
            DEBUG_OUT << " ~Chromosome(" << getName() << ") ";
#endif
        clear();
    }


    GeneticElement*
    Chromosome::
    copy(void) const
    {
        Chromosome* pChrom = new Chromosome(Index_, pFactory_);
        for (size_type i=0; i<nLoci(); i++)
            (pChrom->loci_).push_back( (loci_[i])->copy() );
        return pChrom;
    }

    void
    Chromosome::
    mutate(void)
    {
        for (size_type i=0; i<loci_.size(); i++)
            (loci_[i])->mutate();
    }

    /*
      引数pGEと、thisとの間で組換えを行う。組換えを行った結果の染色体(１本)を返す。
      地図関数はが持っている。
      結果の染色体のNameはthisのNameと同じものとなる。
    */
    GeneticElement*
    Chromosome::
    recombinate(GeneticElement* pGE) const
    {

        Chromosome* pHChrom = dynamic_cast<Chromosome*>(pGE);
        const Chromosome *ch1, *ch2;
        Chromosome* ret = 0;

        if (pHChrom == 0) {
            UTILS::RecoverableException err(UTILS::Exception::CAST, __FILE__, __LINE__);
            err.setMessage("Can not cast a pointer to the class Chromosome.");
            throw err;
        }
        else if (nLoci() != pHChrom->nLoci()) {
            UTILS::RecoverableException err(UTILS::Exception::INCOMPATIBLE, __FILE__, __LINE__);
            err.setMessage("Chromosomes are not homologous.");
            throw err;
        }        
        else {
            // thisとPHChromのどちらに由来する染色体を返すかをシミュレートする。
            if (UTILS::rand_Bernoulli(0.5) == 0) {
                ch1 = this;
                ch2 = pHChrom;
            }
            else {
                ch1 = pHChrom;
                ch2 = this;
            }
        
            // 組換えの有無を表すベクトルを受け取る。
            vector<int> rec = pFactory_->simulRecombination();

            // 受け取ったベクトルを元に、新しい染色体を作る。
            ret = new Chromosome(Index_, pFactory_);
            for (size_type i=0; i<rec.size(); i++)
                if (rec[i] == 0)
                    ret->addElement(ch1->getElement(i));
                else
                    ret->addElement(ch2->getElement(i));

        }
        return ret;
    }


    string
    Chromosome::
    asXML(unsigned int indent) const
    {
        string xml = UTILS::indent(indent); 
        xml +="<chromosome name=\"" + getName() + "\" >\n";
        for (size_type i=0; i<nLoci(); i++) {
            xml += loci_[i]->asXML(indent+INDENT_WIDTH*1);
            xml +="\n";
        }
    
        xml += UTILS::indent(indent);
        xml += "</chromosome>";

        return xml;
    }

    string
    Chromosome::
    asXML(const vector<index_type>& excludes,
          unsigned int indent) const
    {
        string xml;

        if ( find(excludes.begin(), excludes.end(), getIndex()) != excludes.end() ) {
            xml = UTILS::indent(indent); 
            xml += "<chromosome name=\"" + getName() + "\" >\n";
            for (size_type i=0; i<nLoci(); i++) {
                xml += loci_[i]->asXML(excludes, indent+INDENT_WIDTH*1);
                xml +="\n";
            }
            xml += UTILS::indent(indent); 
            xml += "</chromosome>";
        }

        return xml;
    }


    string
    Chromosome::
    getElementName(index_type locIndex) const
    {
        return pFactory_->getElementName(locIndex);
    }

    index_type
    Chromosome::
    getElementIndex(index_type locIndex) const
    {
        return pFactory_->getElementIndex(locIndex);
    }

    double
    Chromosome::
    getLocusPos(index_type locIndex) const
    {
        return pFactory_->getLocusPos(locIndex);
    }

    GeneticElement* 
    Chromosome::
    searchGeneticElement(index_type idx) const
    {
        GeneticElement* pG=0;
        if ( Index_ == idx ) {
            return const_cast<Chromosome*>(this);
        }
        else {
            for (size_type i=0; i<nLoci(); i++) {
                pG = loci_[i]->searchGeneticElement(idx);
                if (pG != 0)
                    return pG;
            }
        }   

        return 0;
    }


}
 
