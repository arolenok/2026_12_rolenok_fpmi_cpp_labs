#include "forward_list_impl.h"

ForwardList::Iterator ForwardList::begin() {
    return Iterator{before_head_.next_};
}

ForwardList::Iterator ForwardList::end() {
    return Iterator{nullptr};
}



ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator{before_head_.next_};
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator{nullptr};
}



ForwardList::ConstIterator ForwardList::cbegin() const {
    return begin();
}

ForwardList::ConstIterator ForwardList::cend() const {
    return end();
}



ForwardList::Iterator ForwardList::before_begin() {
    return Iterator{&before_head_};
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator{&before_head_};
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return before_begin();
}



ForwardList::ForwardList() = default;


ForwardList::ForwardList(const ForwardList& other) : ForwardList() {
    Node* tail = &before_head_;

    for (const Node* current = other.before_head_.next_;
         current != nullptr;
         current = current->next_) {
        tail->next_ = new Node(current->value_);
        tail = tail->next_;
        ++size_;
         }
}



ForwardList::ForwardList(size_t count, int32_t value) : ForwardList() {
    for (size_t i = 0; i < count; ++i) {
        PushFront(value);
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> values) : ForwardList() {
    for (const int32_t* it = values.end(); it != values.begin();) {
        --it;
        PushFront(*it);
    }
}



ForwardList& ForwardList::operator=(const ForwardList& other) {
    ForwardList copy(other);
    std::swap(before_head_.next_, copy.before_head_.next_);
    std::swap(size_, copy.size_);
    return *this;
}



ForwardList::~ForwardList() {
    Clear();
}



void ForwardList::PushFront(int32_t value) {
    Node* new_first = new Node(value);
    new_first->next_ = before_head_.next_;
    before_head_.next_ = new_first;
    ++size_;
}



void ForwardList::PopFront() {
    Node* old_first = before_head_.next_;
    if (old_first == nullptr) {
        return;
    }

    before_head_.next_ = old_first->next_;
    delete old_first;
    --size_;
}



void ForwardList::Remove(int32_t value) {
    Node* previous = &before_head_;

    while (previous->next_ != nullptr) {
        Node* current = previous->next_;

        if (current->value_ == value) {
            previous->next_ = current->next_;
            delete current;
            --size_;
        } else {
            previous = current;
        }
    }
}



void ForwardList::Clear() {
    while (before_head_.next_ != nullptr) {
        PopFront();
    }
}



bool ForwardList::FindByValue(int32_t value) {
    for (int32_t item : *this) {
        if (item == value) {
            return true;
        }
    }

    return false;
}



void ForwardList::Print(std::ostream& out) {
    bool first = true;

    for (int32_t value : *this) {
        if (!first) {
            out << ' ';
        }

        out << value;
        first = false;
    }
}



int32_t ForwardList::Front() const {
    return before_head_.next_->value_;
}



size_t ForwardList::Size() const {
    return size_;
}



void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other || other.before_head_.next_ == nullptr) {
        return;
    }

    Node* destination = pos.position_;
    Node* first = other.before_head_.next_;
    Node* last = first;

    while (last->next_ != nullptr) {
        last = last->next_;
    }

    last->next_ = destination->next_;
    destination->next_ = first;
    other.before_head_.next_ = nullptr;

    size_ += other.size_;
    other.size_ = 0;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other,
                              ConstIterator it) {
    Node* destination = pos.position_;
    Node* previous = it.position_;
    Node* moved = previous->next_;

    if (moved == nullptr || destination == previous || destination == moved) {
        return;
    }

    previous->next_ = moved->next_;
    moved->next_ = destination->next_;
    destination->next_ = moved;

    if (this != &other) {
        ++size_;
        --other.size_;
    }
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other,
                              ConstIterator first, ConstIterator last) {
    Node* destination = pos.position_;
    Node* before_range = first.position_;
    Node* after_range = last.position_;

    if (before_range == after_range || destination == before_range) {
        return;
    }

    Node* range_first = before_range->next_;
    Node* range_last = nullptr;
    size_t moved_count = 0;

    for (Node* current = range_first; current != after_range;
         current = current->next_) {
        if (current == destination) {
            return;
        }
        range_last = current;
        ++moved_count;
         }

    if (range_last == nullptr) {
        return;
    }

    before_range->next_ = after_range;
    range_last->next_ = destination->next_;
    destination->next_ = range_first;

    if (this != &other) {
        size_ += moved_count;
        other.size_ -= moved_count;
    }
}