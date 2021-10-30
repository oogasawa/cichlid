
#include <cichlid/utils/exception.hpp>
#include <cichlid/utils/utils.hpp>

namespace UTILS {

    /**********************
     * class ErrorMessage *
     **********************/

    ErrorMessage::
    ErrorMessage(void)
    {
        this->addMessage(Exception::LOGIC,         "Logic error.");
        this->addMessage(Exception::RUNTIME,       "Runtime error.");
        this->addMessage(Exception::UNEXPECTED,    "Unexpected error.");
        this->addMessage(Exception::ARGUMENT,      "Invalid argument.");
        this->addMessage(Exception::CAST,          "Bad cast.");
        this->addMessage(Exception::OUT_OF_RANGE,  "Out of range.");
        this->addMessage(Exception::OVERFLOW_ERR,  "Overflow.");
        this->addMessage(Exception::UNDERFLOW_ERR, "Underflow.");
        this->addMessage(Exception::INCOMPATIBLE,  "Incompatible objects.");
    }

    void
    ErrorMessage::
    addMessage(unsigned int index, const string & msg)
    {
        message_[index] = msg;
    }


    string
    ErrorMessage::
    getMessage(ErrorCodeType index) const 
    {

        map<ErrorCodeType, string>::const_iterator itr = message_.find(index);
        if ( itr != message_.end() )
            return (*itr).second;
        else
            return "";
    }


    size_type
    ErrorMessage::
    nMessages(void) const 
    {
        return message_.size();
    }


    /*********************
     * class ErrorStatus *
     *********************/

    void
    ErrorStatus::
    addStatus(const string& var, const string& val)
    {
        status_[var] = val;
    }

    StrArrayType
    ErrorStatus::
    getStatus() const 
    {
        size_type row = status_.size();
        size_type  col = 2;
        vector<string> pair(2);
        StrArrayType   ret;

        map<string, string>::const_iterator p;
        size_type i=0;
        for (p=status_.begin(); p != status_.end(); p++) {
            pair[0] = (*p).first;
            pair[1] = (*p).second;
            ret.push_back(pair);
            i++;
        }

        return ret;
    }


    /*********************
     *  class Exception  *
     *********************/

    string
    Exception::
    report(void) const
    {
        string ret;
        ret  = theErrorMessages().getMessage( getErrorCode() );
        ret += " (";
        ret += getFileName();
        ret += ":";
        ret += UTILS::toString( getLine() );
        ret += ")\n";

        ret += getMessage();

        StrArrayType status = getStatus();
        if ( status.size() > 0)
            for (size_type i=0; i< status.size(); i++) {
                ret +=  "   ";
                ret += status[i][0];
                ret += " = ";
                ret += status[i][1];
                ret += "\n";
            }

        return ret;
    }

    string
    Exception::
    report(const string& file, int line, const string& func) const
    {
        string ret = report();
    
        ret += "caught at ";
        ret += file;
        ret += ":";
        ret += UTILS::toString( line );

        if (func.length() > 0) {
            ret += " (";
            ret += func;
            ret += ")";
        }
    
        ret += "\n";
        return ret;
    }



    string
    FetalException::
    getMessage(void) const
    {
        string ret;
        for (size_type i=0; i<additionalMsg_.size(); i++) {
            ret += additionalMsg_[i];
            ret += "\n";
        }
        return ret;
    }

    void 
    FetalException::
    setMessage(const string& msg)
    {
        additionalMsg_.resize(1);
        additionalMsg_[0] = msg;
    }


    string
    RecoverableException::
    getMessage(void) const
    {
        string ret;
        for (size_type i=0; i<additionalMsg_.size(); i++) {
            ret += additionalMsg_[i];
            ret += "\n";
        }
        return ret;
    }

    void 
    RecoverableException::
    setMessage(const string& msg)
    {
        additionalMsg_.resize(1);
        additionalMsg_[0] = msg;
    }


    /************************
     * non-member functions *
     ************************/

    ostream& 
    operator<<(ostream& dest, const Exception& err)
    {
        dest << err.report();

        return dest;
    }

    ErrorMessage&
    theErrorMessages(void)
    {
        static ErrorMessage THE_ERROR_MESSAGE;
        return THE_ERROR_MESSAGE;
    }

} // the end of the namespace UTILS.

