/* 
 * PedigreeFactory.cpp :  
 * Time-stamp: <02/07/15 17:45:01 oogasawa> 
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


#include <cichlid/simul/Pedigree.hpp>
#include <cichlid/simul/PedigreeFactory.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {


    string
    PedigreeFactory::
    getFathersName(const string& name) const
    {
        map<string, PedigreeNode>::const_iterator itr;
        itr = nodes_.find(name);
        if ( itr != nodes_.end() )
            return (itr->second).getFathersName();
        else
            return "";
    }

    string
    PedigreeFactory::
    getMothersName(const string& name) const
    {
        map<string, PedigreeNode>::const_iterator itr;
        itr = nodes_.find(name);
        if ( itr != nodes_.end() )
            return (itr->second).getMothersName();
        else
            return "";
    }

    Pedigree* 
    PedigreeFactory::
    getInstance(const string& name) const
    {

        PrintDebug dbg(__FILE__, __LINE__);

        Pedigree* pPed = new Pedigree;
        pPed->setName(name);
        pPed->setFactory(this);

        vector<string> fds = getFoundersNames();
        string nm;
        PedigreeNode* pMember = 0;
        Organism*     pOrg = 0;
        map<string, PedigreeNode>::const_iterator itr;
        for (size_type i=0; i<fds.size(); i++) {
            nm  = fds[i];
            itr = nodes_.find(nm);
            pOrg = (itr->second).getFactory()->getInstance(nm);
            pPed->addMember(pOrg); // shallow copy.
        }
#ifndef CICHLName_RELEASE
            dbg.reset(__FILE__, __LINE__);
            dbg.addStatus("", pPed->asXML());
            dbg.print();
#endif
        pPed->simulateNonFounder();

        return pPed;
    }

    /** founderのNameのvectorを返す。
     */
    vector<string>
    PedigreeFactory::
    getFoundersNames(void) const
    {
        vector<string> names;
        map<string, PedigreeNode>::const_iterator itr;
        for (itr = nodes_.begin(); itr != nodes_.end(); itr++)
            if (isFounder(itr->first))
                names.push_back(itr->first);

        return names;
    }

    vector<string>
    PedigreeFactory::
    getNonFoundersNames(void) const
    {
        vector<string> names;
        map<string, PedigreeNode>::const_iterator itr;
        for (itr = nodes_.begin(); itr != nodes_.end(); itr++)
            if (isNonFounder(itr->first))
                names.push_back(itr->first);

        return names;
    }

    size_type
    PedigreeFactory::
    nFounders(void) const
    {
        size_type num=0;
        map<string, PedigreeNode>::const_iterator itr;
        for (itr = nodes_.begin(); itr != nodes_.end(); itr++)
            if (isFounder(itr->first))
                num++;

        return num;
    }


    size_type
    PedigreeFactory::
    nNonFounders(void) const
    {
        size_type num=0;
        map<string, PedigreeNode>::const_iterator itr;
        for (itr = nodes_.begin(); itr != nodes_.end(); itr++)
            if (isNonFounder(itr->first))
                num++;

        return num;
    }
    

    string
    PedigreeFactory::
    asXML(unsigned int indent) const
    {
        string xml;
        try {
            xml = UTILS::indent(indent);
            xml += "<pedigree-parameters>\n";
            xml += printRelation(indent+INDENT_WIDTH);
            xml += "\n";
            xml += printFounders(indent+INDENT_WIDTH);
            xml += "\n";
            xml += UTILS::indent(indent);
            xml += "</pedigree-parameters>";
        }
        catch (UTILS::RecoverableException& err) {
            cerr << err.report(__FILE__, __LINE__, "PedigreeFactory::asXML") << endl;
            throw;
        }

        return xml;
    }

    string
    PedigreeFactory::
    printRelation(unsigned int indent) const
    {
        string xml;
        try {
            xml = UTILS::indent(indent);
            xml += "<relation>\n";

            map<string, PedigreeNode>::const_iterator itr;
            for (itr = nodes_.begin(); itr != nodes_.end(); itr++) {
                xml += UTILS::indent(indent+INDENT_WIDTH);
                xml += "<individual name=\"";
                xml += itr->first;
                xml += "\" father=\"";
                xml += (itr->second).getFathersName();
                xml += "\" mother=\"";
                xml += (itr->second).getMothersName();
                xml += "\" />\n";
            }

            xml += UTILS::indent(indent);
            xml += "</relation>";
        }
        catch (UTILS::RecoverableException& err) {
            cerr << err.report(__FILE__, __LINE__, "PedigreeFactory::printRelations") << endl;
            throw;
        }

        return xml;
    }

    string
    PedigreeFactory::
    printFounders(unsigned int indent) const
    {
        string xml;
        try {
            xml = UTILS::indent(indent);
            xml += "<founders-parameters>\n";

            map<string, PedigreeNode>::const_iterator itr;
            for (itr = nodes_.begin(); itr != nodes_.end(); itr++) {
                if ( isFounder(itr->first) ) 
                    xml += (itr->second).getFactory()->asXML(indent+INDENT_WIDTH);
            }

            xml += UTILS::indent(indent);
            xml += "</founders-parameters>";
        }
        catch (UTILS::RecoverableException& err) {
            cerr << err.report(__FILE__, __LINE__, "PedigreeFactory::printFounders") << endl;
            throw;
        }


        return xml;
    }


}
