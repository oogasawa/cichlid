
#include <string>
#include <cichlid/simul/Organism.hpp>
#include <cichlid/utils/PrintDebug.hpp>

namespace CIC {

    using namespace std;

    string
    Organism::
    asXML(unsigned int indent) const
    {
        string ret;

        ret = UTILS::indent(indent);
        ret += "<individual name=\"";
        ret += getName();
        ret += "\" nuclear-phase=\"";
        ret += UTILS::toString(getNuclearPhase());
        ret += "\" number-of-linkage-groups=\"";
        ret += UTILS::toString(nLinkageGroups());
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
                ret += getGeneticElement(i, j)->asXML(indent+INDENT_WIDTH);
                ret += "\n";
            }

        ret += UTILS::indent(indent);
        ret += "</individual>";
    
        return ret;
    }




    string
    Organism::
    asXML(const vector<index_type>& excludes,
          unsigned int indent) const
    {
        string ret;

        ret = UTILS::indent(indent);
        ret += "<individual name=\"";
        ret += getName();
        ret += "\" nuclear-phase=\"";
        ret += UTILS::toString(getNuclearPhase());
        ret += "\" number-of-linkage-groups=\"";
        ret += UTILS::toString(nLinkageGroups());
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
                ret += getGeneticElement(i,j)->asXML(excludes, indent+INDENT_WIDTH);
                ret += "\n";
            }

        ret += UTILS::indent(indent);
        ret += "</individual>";
    
        return ret;
    }




    Organism* 
    fertilize(const string& name, Organism* pMother, Organism* pFather)
    {
        Organism* pEgg   = pMother->meiosis();
        Organism* pSperm = pFather->meiosis();

        Organism* pChild = pEgg->copulate(pSperm); // deep copy.

        pChild->setName(name);

        return pChild; // shallow copy.
    }

}
  
