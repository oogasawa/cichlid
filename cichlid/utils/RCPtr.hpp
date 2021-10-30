#ifndef CICHLID_RCPtr_HPP
#define CICHLID_RCPtr_HPP

#include <cichlid/utils/defs.hpp>

namespace UTILS {

    /** 
     * リファレンスカウントのためのスマートポインタクラス。
     * ハンドルクラスのオブジェクトはこのスマートポインタを使ってレップクラスのオブジェクトを指す。
     */
    template <class T>
    class RCPtr {

        T* pointee_;

        void init(void) 
        {
            if (pointee_ == 0)
                return;
            if (pointee_->isShareable() == false) {
                pointee_ = new T(*pointee_);
            }
            pointee_->addReference();
        }

    public:
        /** Default constructor. 暗黙の型変換を禁じない。
         *  @param  realPtr 通常のポインタ変数。RCObjectクラスから継承されたクラスのオブジェクトを指しているか、何も指していない(すなわち値0を持つ)かのいずれかであることが要請される。
         *  もし、引数で与えられたポインタ変数が、RCObjectクラスから継承されたクラスのオブジェクトを指しているなら、
         *  そのオブジェクトのアドレスをスマートポインタが保持する。したがってrealPtrに対してdeleteを行ってはならない。
         *  オブジェクトのリファレンスカウンタのインクリメントも行われる。
         */
        RCPtr(T* realPtr=0) : pointee_(realPtr) { init(); } 

        /** Copy constructor. 
            引数となっているスマートポインタがなんらかのオブジェクトを指しているなら、
            そのオブジェクトのリファレンスカウントがインクリメントされる。*/
        RCPtr(const RCPtr& rhs) : pointee_(rhs.pointee_) { init(); }

        /** Destructor.
            スマートポインタが破壊されるとき、指し先のリファレンスカウントがデクリメントされる。 */
        ~RCPtr(void) 
        {
            if (DEBUG_DESTRUCTOR)
                DEBUG_OUT << " ~RCPtr";

            if (pointee_)
                pointee_->removeReference();
        }

        /** 代入演算子.
            スマートポインタが現在指しているオブジェクトのリファレンスカウントをデクリメントする。
            その後、引数として与えられたスマートポインタがオブジェクトを指しているならば、
            そのオブジェクトのリファレンスカウントをインクリメントする。 */
        RCPtr& operator=(const RCPtr& rhs) 
        {
            if (pointee_ != rhs.pointee_) {
                if (pointee_)
                    pointee_->removeReference();
                pointee_ = rhs.pointee_;
                init();
            }
            return *this;
        }

        /// 構造体間接参照演算子
        T* operator->() const { return pointee_; }

        /// 間接参照演算子
        T& operator*()  const { return *pointee_; }
    };

}

#endif
