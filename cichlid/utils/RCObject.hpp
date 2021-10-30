#ifndef CICHLID_RCObject_HPP
#define CICHLID_RCObject_HPP

#include <iostream>
#include <cichlid/utils/defs.hpp>

namespace UTILS {

    using namespace std;
    /** レップクラスのための基底クラス。リファレンスカウンタの操作を行う。
     *  コンストラクタはリファレンスを0にセットする。
     *  RCObjectクラスのオブジェクトの作成者は、自分が作ったオブジェクトをなんらかの形で参照しているはずなので、
     *  カウンタは1となるはずである。このカウンタを1にする作業は、明示的に行わなければならない。
     *  実際には、RCPtrスマートポインタによってカウンタが1にされる。
     *  "More Effective C++" 項目29参照。
     */
    class RCObject {
    protected:
        int refCount_;
        bool shareable_;

    public:
        /// Default constructor. カウンタを0にセットする。
        RCObject(void) : refCount_(0), shareable_(true) {}

        /// Copy constructor. カウンタを0にセットする。
        RCObject(const RCObject& rhs) : refCount_(0), shareable_(true) {}

        /// 代入演算子. 
        RCObject& operator=(const RCObject& rhs) { return *this;}
    
        /// Destructor.
        virtual ~RCObject() {
#ifndef CICHLID_RELEASE
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~RCObject";
#endif
        };

        /// リファレンスカウンタをインクリメントする。
        void  addReference();

        /// リファレンスカウンタをデクリメントする。
        void  removeReference();
    
        /// "共有不能"フラグをセットする。
        void  markUnshareable();

        /// オブジェクトが"共有可能"であるかどうかを返す。
        bool  isShareable() const;

        /// オブジェクトが共有されているかどうか(リファレンスカウンタの値が1より大きいかどうか)を返す。
        bool  isShared() const;

        /// リファレンスカウンタの現在の値を返す。
        int   getCount() const { return refCount_; }
    };

}

#endif
