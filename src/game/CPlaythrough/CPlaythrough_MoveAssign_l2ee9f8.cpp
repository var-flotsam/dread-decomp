// Unit 424 (CPlaythrough's neighbours): the move assignment of an iterator value over owned records
// keyed by string ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "game/UnkObject_71002ec674.h"
#include "types.h"

using base::global::CStrId;

// A record owned through a pointer; moving leaves the source empty.
struct UnkRecordPtr_l2ee9f8 {
    UnkObject_71002ec674* ptr;

    UnkObject_71002ec674* Release() {
        UnkObject_71002ec674* p = ptr;
        ptr = nullptr;
        return p;
    }
    void Reset(UnkObject_71002ec674* p) {
        UnkObject_71002ec674* old = ptr;
        ptr = p;
        if (old)
            delete old;
    }
    UnkRecordPtr_l2ee9f8& operator=(UnkRecordPtr_l2ee9f8&& other) {
        Reset(other.Release());
        return *this;
    }
};

typedef base::UnkIterValue<UnkRecordPtr_l2ee9f8, CStrId> UnkRecordIterValue_l2ee9f8;

// Moves the (id, record) pair `other` holds or refers to into the one `self` holds or refers to.
UnkRecordIterValue_l2ee9f8* fn_71002ee9f8(UnkRecordIterValue_l2ee9f8* self, UnkRecordIterValue_l2ee9f8* other) {
    if (other->state == 1) {
        self->Index().ReleaseAndTake(other->value.index);
        self->Element() = static_cast<UnkRecordPtr_l2ee9f8&&>(other->value.element);
    } else if (other->state == 2) {
        CStrId& key = *const_cast<CStrId*>(other->ref.index);
        self->Index().ReleaseAndTake(key);
        UnkRecordPtr_l2ee9f8& src = *other->ref.element;
        self->Element() = static_cast<UnkRecordPtr_l2ee9f8&&>(src);
    }
    return self;
}
