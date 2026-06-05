/* 
 * ChromosomeFactory.cpp : 
 * Time-stamp: <02/07/23 18:00:59 oogasawa> 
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
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/utils.hpp>
#include <cichlid/simul/Chromosome.hpp>
#include <cichlid/simul/ChromosomeFactory.hpp>
#include <cichlid/simul/GeneticElementFactory.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {

    GeneticElement*
    ChromosomeFactory::
    getInstance(const string& id)
    {
        string elemName;
        Chromosome* pChrom = new Chromosome(id, this);

        for (size_type i=0; i<nLoci(); i++) {

            // Get the ElementName of the i-th locus on this chromosome.
            elemName = getElementName(i);

            // Construct a GeneticElement object.
            pChrom->addElement( factories_[i]->getInstance( elemName ));
        }

        return pChrom;
    }



    // [実装詳細]
    // ParamLocusNames, ParamLocusPosクラスの書き換えを行う、唯一の関数。
    // これらのクラスのオブジェクトは、ChromosomeFactoryオブジェクトと、それによって作られる
    // Chromosomeオブジェクトから、スマートポインタによって指され、reference countによって
    // メモリ管理が行われるが、書き換えが出来るのは、ChromosomeFactoryオブジェクトだけである。
    void
    ChromosomeFactory::
    addLocus(GeneticElementFactory* pGEF, const string& id, double pos)
    {
 
        // セントロメアからの位置の情報をspLocusPos_にセットする。
        // この際、昇順にソートしたときに染色体中の何番目の要素となるか、を変数indexに返す。
        // C言語の伝統に従い、最初の要素は0番と数える。
        index_type index = _addLocusPos(pos);

        //spLocusName_は遺伝子座の識別子のリストを指している。
        //ここで遺伝子座の識別子をindex番目の要素としてセットする。
        _addLocusName(id, index);
    
        // factories_データメンバのindex番目にポインタ変数pGEFをshallow copyする。
        vector<GeneticElementFactory*>::iterator itr = factories_.begin();
        factories_.insert(itr+index, pGEF); // shallow copy.
    }


    GeneticElementFactory*
    ChromosomeFactory::
    getLowerFactory(size_type index) const
    {
        if ( index <  nLoci() )
            return factories_[index]; // return a shallow copy of a GeneticElementFactory object.

        else {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, __FILE__, __LINE__);
            err.addStatus("index", UTILS::toString(index));
            throw err;
        }       
    }

    string
    ChromosomeFactory::
    asXML(unsigned int indent) const
    {

        string xml;
        xml += UTILS::indent(indent);
        xml += "<chromosome-parameters>\n";

        for (size_type i=0; i<nLoci(); i++) {
	  getLowerFactory(i)->setMapPos( getLocusPos(i) );
	  getLowerFactory(i)->setName( getElementName(i) );
	  xml += getLowerFactory(i)->asXML(indent+INDENT_WIDTH);
	  xml += "\n";
        }
        xml += UTILS::indent(indent);
        xml += "</chromosome-parameters>";
    
        return xml;
    }


    /*
      遺伝子座の位置に関するベクトルlocusPos_を用いて、組換えベクトルを作成する。
 
    */
    vector<int> 
    ChromosomeFactory::
    simulRecombination(void) const
    {
#ifndef CICHLID_RELEASE
        PrintDebug dbg(__FILE__, __LINE__);
        dbg.addStatus("nLoci()", UTILS::toString(nLoci()));
        dbg.print();
#endif
        double current_pos = 0.0;
        vector<int>        ret;
        vector<double>     rate(2);
        for (size_type i=0; i<nLoci(); i++) {
            current_pos = abs( locusPos_[i] ); 
            rate[1]     = pMapFunc_(current_pos/100.0);
            rate[0]     = 1.0 - rate[1];

#ifndef CICHLID_RELEASE
            dbg.reset(__FILE__, __LINE__);
            dbg.addStatus("rate", UTILS::toString(rate, " "));
            dbg.print();
#endif

            ret.push_back( UTILS::pick_up(rate) );
        }

#ifndef CICHLID_RELEASE
        dbg.reset(__FILE__, __LINE__);
        dbg.addStatus("recombination vector", UTILS::toString(ret, " "));
        dbg.print();
#endif

        return ret;
    }



    index_type
    ChromosomeFactory::
    _addLocusPos(double pos)
    {
        locusPos_.push_back(pos);
        sort(locusPos_.begin(), locusPos_.end());
    
        index_type index = 0;
        for (vector<double>::const_iterator itr=locusPos_.begin();
             itr != locusPos_.end(); itr++, index++)
            if ( *itr == pos )
                return index;

        // throw an exception.
        UTILS::RecoverableException err(UTILS::Exception::UNEXPECTED, __FILE__, __LINE__);
        throw err;

    }


    void
    ChromosomeFactory::
    _addLocusName(const string& id, index_type locIndex)
    {
        index_type geneIndex = theElementNames().addName(id); // theElementNames内に於けるidのインデックス

        vector<index_type>::iterator itr = locusOrder_.begin();
        locusOrder_.insert(itr+locIndex, geneIndex);
    }


    index_type
    ChromosomeFactory::
    getElementIndex(index_type locIndex) const
    {
        if ( locIndex < nLoci() ) 
            return locusOrder_[locIndex];
        else {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, __FILE__, __LINE__);
            err.addStatus("Locus index", UTILS::toString(locIndex));
            throw err;
        }
    }

    string
    ChromosomeFactory::
    getElementName(index_type locIndex) const
    {
        if ( locIndex < nLoci() ) 
            return theElementNames().getName( locusOrder_[locIndex] );
        else {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, __FILE__, __LINE__);
            err.addStatus("Locus index", UTILS::toString(locIndex));
            throw err;
        }

    }


    double
    ChromosomeFactory::
    getLocusPos(index_type locIndex) const
    {
        if ( locIndex < nLoci() ) 
            return locusPos_[locIndex];
        else {
            UTILS::RecoverableException err(UTILS::Exception::ARGUMENT, __FILE__, __LINE__);
            err.addStatus("Locus index", UTILS::toString(locIndex));
            throw err;
        }
    }



}
