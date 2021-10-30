
#include <iostream>
#include <cichlid/utils/RCObject.hpp>

namespace UTILS {

    using namespace std;


    void
    RCObject::
    addReference(void)
    {
        ++refCount_;
    }

    void
    RCObject::
    removeReference(void)
    {
        if (--refCount_ == 0)
            delete this;
    }

    void
    RCObject::
    markUnshareable(void)
    {
        shareable_ = false;
    }

    bool
    RCObject::
    isShareable(void) const
    {
        return shareable_;
    }


    bool
    RCObject::
    isShared(void) const
    {
        return refCount_ > 1;
    }

}
