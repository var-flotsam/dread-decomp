#pragma once

// The key-element iterator of a reflected vector, CollectionTypeMapper<CRntVector<T>>::TKeyElementIterator
// (base/reflection/CollectionTypeMapper.h; a keyed collection's is laid out otherwise), and the pair every
// collection's yields, base::reflection::KeyElementValue<C>: reflection's names, laid out here under
// placeholder names per element and key type (fn_71002b8e3c, fn_71000bc1b0, fn_71000cd4cc and their copies).
// The iterator holds its position (index, element) and a pair that is empty, owns a copy, or refers to the
// iterator's own index and element. The members' names are inferred.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

namespace base {

// K is the key's type: u32 (the element's index) for arrays, the key (e.g. a string id) for keyed
// collections, which `index` holds too.
template <class T, class K = u32>
struct UnkIterValue {
    struct Value {
        K index;
        T element;
    };
    struct Ref {
        const K* index;
        T* element;
    };
    union {
        Value value;
        Ref ref;
    };
    s32 state;  // 0 empty, 1 owns `value`, 2 refers through `ref`

    UnkIterValue() : state(0) {}
    ~UnkIterValue() { Reset(); }

    // Takes over an owned pair, or moves out the pair a reference points to (fn_71000ceb44,
    // fn_71002433a0 and their copies). The reference is read whole before the stores.
    UnkIterValue(UnkIterValue&& other) : state(0) {
        if (other.state == 1) {
            state = 1;
            new (&value) Value(static_cast<Value&&>(other.value));
        } else if (other.state == 2) {
            state = 1;
            Ref r = other.ref;
            new (&value) Value{static_cast<K&&>(*const_cast<K*>(r.index)), static_cast<T&&>(*r.element)};
        }
    }

    // Copy-assigns the pair, whichever way each side holds it: a side that refers to a key and element is
    // read or written through (fn_71000ceba4 and its copies).
    UnkIterValue& operator=(const UnkIterValue& other) {
        if (this != &other) {
            Index() = other.Index();
            Element() = other.Element();
        }
        return *this;
    }

    // Trivially destructible elements take a switch, which the original lowers as a range
    // check where the reset is followed by SetRef (fn_71000bc1b0).
    void Reset() {
        if constexpr (__has_trivial_destructor(Value)) {
            switch (state) {
            case 1:
                state = 0;
                break;
            case 2:
                state = 0;
                break;
            }
        } else {
            if (state == 2) {
            } else if (state == 1) {
                value.~Value();
            } else {
                return;
            }
            state = 0;
        }
    }

    void SetRef(const K* index, T* element) {
        Reset();
        state = 2;
        ref.index = index;
        ref.element = element;
    }

    K& Index() { return state == 2 ? *const_cast<K*>(ref.index) : value.index; }
    T& Element() { return state == 2 ? *ref.element : value.element; }

    // Move-assigns the pair `other` owns or refers to (nothing when it is empty): the key is copied, the
    // element moved (fn_71002b954c and its copies).
    UnkIterValue& operator=(UnkIterValue&& other) {
        if (this != &other) {
            if (other.state == 1) {
                Index() = other.value.index;
                Element() = static_cast<T&&>(other.value.element);
            } else if (other.state == 2) {
                Index() = *other.ref.index;
                Element() = static_cast<T&&>(*other.ref.element);
            }
        }
        return *this;
    }

    const K& Index() const { return state == 2 ? *ref.index : value.index; }
    const T& Element() const { return state == 2 ? *ref.element : value.element; }
};

template <class T, class K>
bool operator==(const UnkIterValue<T, K>& a, const UnkIterValue<T, K>& b) {
    if (a.Index() != b.Index())
        return false;
    const T* x = a.state == 2 ? a.ref.element : &a.value.element;
    const T* y = b.state == 2 ? b.ref.element : &b.value.element;
    return *x == *y;
}

// The same comparison with the elements copied out first (fn_71000cea70 and its copies; 8-byte
// elements).
template <class T, class K = u32>
bool refl_IterValueEqualByValue(const UnkIterValue<T, K>& a, const UnkIterValue<T, K>& b) {
    if (a.Index() != b.Index())
        return false;
    T x = a.state == 2 ? *a.ref.element : a.value.element;
    T y = b.state == 2 ? *b.ref.element : b.value.element;
    return x == y;
}

template <class T, class K>
struct UnkCollectionIter;
template <class T, class K>
void refl_IterSync(UnkCollectionIter<T, K>* it);

// K is u32 in every instance: only a vector's iterator has this layout.
template <class T, class K = u32>
struct UnkCollectionIter {
    K index;
    T* element;
    UnkIterValue<T, K> current;

    UnkCollectionIter(K index, T* element) : index(index), element(element) {
        if (element)
            current.SetRef(&this->index, element);
    }

    // Copies the position, then points the pair at it again (reflection's copies of an iterator).
    UnkCollectionIter(const UnkCollectionIter& other) : index(other.index), element(other.element) {
        refl_IterSync(this);
    }

    UnkCollectionIter& operator=(const UnkCollectionIter& other) {
        if (this != &other) {
            index = other.index;
            element = other.element;
            refl_IterSync(this);
        }
        return *this;
    }
};

// Re-points an iterator's current value at its index and element, or resets it when there is no
// element (fn_7100f4af08, fn_71004a6d74 and their identical copies).
template <class T, class K>
void refl_IterSync(UnkCollectionIter<T, K>* it) {
    if (it->element)
        it->current.SetRef(&it->index, it->element);
    else
        it->current.Reset();
}

// Constructs a value that refers to the (key, element) a reference holds (fn_71000c3b5c and
// its shape copies; only the value's size varies).
template <class T, class K = u32>
void refl_IterValueFromRef(UnkIterValue<T, K>* self, const typename UnkIterValue<T, K>::Ref* r) {
    self->state = 0;
    self->SetRef(r->index, r->element);
}

// Type-erased helpers of a pair's reflected class: its move construction (CType+0x38), destruction (+0x40)
// and copy assignment (+0x48).
template <class T, class K = u32>
void refl_IterValueMove(void* dst, const void* src) {
    new (dst) UnkIterValue<T, K>(static_cast<UnkIterValue<T, K>&&>(*static_cast<UnkIterValue<T, K>*>(const_cast<void*>(src))));
}

template <class T, class K = u32>
void refl_IterValueDestroy(void* obj) {
    static_cast<UnkIterValue<T, K>*>(obj)->~UnkIterValue();
}

template <class T, class K = u32>
void* refl_IterValueCopy(void* dst, const void* src) {
    return &(*static_cast<UnkIterValue<T, K>*>(dst) = *static_cast<const UnkIterValue<T, K>*>(src));
}

// The collection functions a reflected array type points to.
template <class T>
void refl_Begin(const global::CRntVector<T>* v, UnkCollectionIter<T>* out) {
    *out = UnkCollectionIter<T>(0, v->data);
}

template <class T>
void refl_End(const global::CRntVector<T>* v, UnkCollectionIter<T>* out) {
    *out = UnkCollectionIter<T>(v->count, v->data + v->count);
}

template <class T>
void refl_Erase(global::CRntVector<T>* v, const UnkCollectionIter<T>* it) {
    v->EraseAt(it->index);
}

}  // namespace base
