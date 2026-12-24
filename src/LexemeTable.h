#pragma once

#include "Array.h"
#include "Token.h"

class LexemeTable {
public:
    LexemeTable();
    ~LexemeTable();
    LexemeTable(const LexemeTable&) = delete;
    LexemeTable& operator=(const LexemeTable&) = delete;

    Index intern(Kind kind, const char* data, Index length);
    Index size() const { return entries_.size(); }
    void write(std::ostream& out, Index index) const;
    void print(std::ostream& out) const;

private:
    struct Entry {
        const char* text = nullptr;
        Index length = 0;
        Kind kind = Kind::Invalid;
        std::size_t hash = 0;
        Index next = none;
    };

    Array<Entry> entries_;
    Index bucketCount_ = 16;
    Index* buckets_;
    void grow();
};
