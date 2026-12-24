#include "LexemeTable.h"

#include <memory>

LexemeTable::LexemeTable() : buckets_(new Index[bucketCount_]) {
    for (Index i = 0; i < bucketCount_; ++i) {
        buckets_[i] = none;
    }
}

LexemeTable::~LexemeTable() {
    for (Index i = 0; i < entries_.size(); ++i) {
        delete[] entries_[i].text;
    }
    delete[] buckets_;
}

void LexemeTable::grow() {
    if (bucketCount_ > std::numeric_limits<Index>::max() / 2) {
        throw std::length_error("Превышен размер хеш-таблицы");
    }
    const Index capacity = bucketCount_ * 2;
    Index* expanded = new Index[capacity];
    for (Index i = 0; i < capacity; ++i) {
        expanded[i] = none;
    }
    for (Index i = 0; i < entries_.size(); ++i) {
        Entry& entry = entries_[i];
        const Index bucket = entry.hash % capacity;
        entry.next = expanded[bucket];
        expanded[bucket] = i;
    }
    delete[] buckets_;
    buckets_ = expanded;
    bucketCount_ = capacity;
}

Index LexemeTable::intern(Kind kind, const char* data, Index length) {
    // Умножение и сложение выполняются с переполнением беззнакового числа.
    std::size_t hash = 0;
    for (Index i = 0; i < length; ++i) {
        hash = hash * 31 + static_cast<unsigned char>(data[i]);
    }
    Index bucket = hash % bucketCount_;
    for (Index i = buckets_[bucket]; i != none; i = entries_[i].next) {
        const Entry& entry = entries_[i];
        if (entry.kind != kind || entry.hash != hash || entry.length != length) {
            continue;
        }
        Index matched = 0;
        while (matched < length && entry.text[matched] == data[matched]) {
            ++matched;
        }
        if (matched == length) {
            return i;
        }
    }
    if (entries_.size() >= bucketCount_) {
        grow();
        bucket = hash % bucketCount_;
    }

    std::unique_ptr<char[]> copy(new char[length]);
    for (Index i = 0; i < length; ++i) {
        copy[i] = data[i];
    }
    const Index index = entries_.push({copy.get(), length, kind, hash, buckets_[bucket]});
    copy.release();
    buckets_[bucket] = index;
    return index;
}

void LexemeTable::write(std::ostream& out, Index index) const {
    if (index == none) {
        out << "<конец файла>";
        return;
    }
    const Entry& entry = entries_[index];
    const char* hex = "0123456789ABCDEF";
    for (Index i = 0; i < entry.length; ++i) {
        const auto c = static_cast<unsigned char>(entry.text[i]);
        if (c >= 32 && c <= 126 && c != '\\' && c != '"') {
            out.put(static_cast<char>(c));
        } else {
            out << "\\x" << hex[c / 16] << hex[c % 16];
        }
    }
}

void LexemeTable::print(std::ostream& out) const {
    out << "Тип лексемы | Лексема | Индекс в хеш-таблице\n";
    for (Index i = 0; i < entries_.size(); ++i) {
        const Entry& entry = entries_[i];
        out << categoryName(entry.kind) << " (" << kindName(entry.kind) << ") | ";
        write(out, i);
        out << " | " << i << '\n';
    }
}
