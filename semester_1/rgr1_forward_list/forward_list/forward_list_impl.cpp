#include "forward_list_impl.h"

ForwardList::Iterator ForwardList::begin() {
    return Iterator(head_->next_);
}

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(head_->next_);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(head_->next_);
}

ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(head_);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(head_);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(head_);
}

ForwardList::ForwardList() : head_(new Node(0)), size_(0) {
}

ForwardList::ForwardList(const ForwardList& other) : head_(new Node(0)), size_(0) {
    Node* tail = head_;
    Node* curr = other.head_->next_;
    while (curr != nullptr) {
        tail->next_ = new Node(curr->value_);
        tail = tail->next_;
        curr = curr->next_;
        ++size_;
    }
}

ForwardList::ForwardList(size_t count, int32_t value) : head_(new Node(0)), size_(0) {
    for (size_t i = 0; i < count; ++i) {
        PushFront(value);
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> list) : head_(new Node(0)), size_(0) {
    Node* tail = head_;
    for (int32_t value : list) {
        tail->next_ = new Node(value);
        tail = tail->next_;
        ++size_;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this == &other) {
        return *this;
    }

    Clear();

    Node* tail = head_;
    Node* curr = other.head_->next_;
    while (curr != nullptr) {
        tail->next_ = new Node(curr->value_);
        tail = tail->next_;
        curr = curr->next_;
        ++size_;
    }

    return *this;
}

ForwardList::~ForwardList() {
    Clear();
    delete head_;
}

void ForwardList::PushFront(int32_t value) {
    Node* new_node = new Node(value);
    new_node->next_ = head_->next_;
    head_->next_ = new_node;
    ++size_;
}

void ForwardList::PopFront() {
    if (head_->next_ == nullptr) {
        return;
    }
    Node* to_delete = head_->next_;
    head_->next_ = to_delete->next_;
    delete to_delete;
    --size_;
}

void ForwardList::Remove(int32_t value) {
    Node* prev = head_;
    while (prev->next_ != nullptr) {
        if (prev->next_->value_ == value) {
            Node* to_delete = prev->next_;
            prev->next_ = to_delete->next_;
            delete to_delete;
            --size_;
        } else {
            prev = prev->next_;
        }
    }
}

void ForwardList::Clear() {
    while (head_->next_ != nullptr) {
        PopFront();
    }
}

bool ForwardList::FindByValue(int32_t value) {
    Node* curr = head_->next_;
    while (curr != nullptr) {
        if (curr->value_ == value) {
            return true;
        }
        curr = curr->next_;
    }
    return false;
}

void ForwardList::Print(std::ostream& out) {
    Node* curr = head_->next_;
    while (curr != nullptr) {
        out << curr->value_;
        if (curr->next_ != nullptr) {
            out << " ";
        }
        curr = curr->next_;
    }
}

int32_t ForwardList::Front() const {
    return head_->next_->value_;
}

size_t ForwardList::Size() const {
    return size_;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other || other.head_->next_ == nullptr) {
        return;
    }

    Node* pos_node = pos.position_;
    Node* last_other = other.head_->next_;
    while (last_other->next_ != nullptr) {
        last_other = last_other->next_;
    }

    last_other->next_ = pos_node->next_;
    pos_node->next_ = other.head_->next_;
    other.head_->next_ = nullptr;

    size_ += other.size_;
    other.size_ = 0;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* pos_node = pos.position_;
    Node* it_node = it.position_;

    if (it_node == nullptr || it_node->next_ == nullptr) {
        return;
    }

    Node* target = it_node->next_;
    if (pos_node == it_node || pos_node == target) {
        return;
    }

    it_node->next_ = target->next_;
    target->next_ = pos_node->next_;
    pos_node->next_ = target;

    --other.size_;
    ++size_;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator first, ConstIterator last) {
    Node* pos_node = pos.position_;
    Node* first_node = first.position_;
    Node* last_node = last.position_;

    if (first_node == nullptr || first_node == last_node || first_node->next_ == last_node) {
        return;
    }

    Node* first_moved = first_node->next_;
    Node* before_last = first_moved;
    size_t moved_count = 1;

    while (before_last->next_ != last_node) {
        before_last = before_last->next_;
        ++moved_count;
    }

    first_node->next_ = last_node;
    before_last->next_ = pos_node->next_;
    pos_node->next_ = first_moved;

    size_ += moved_count;
    other.size_ -= moved_count;
}