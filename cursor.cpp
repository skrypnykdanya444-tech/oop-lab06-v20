#include "cursor.h"
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

int Cursor::live_ = 0;
Cursor::Cursor() noexcept { ++live_; }
Cursor::Cursor(int x, int y, CursorKind kind, int size, bool visible) {
    Init(x, y, kind, size, visible);
    ++live_;
}
Cursor::Cursor(const Cursor& other) noexcept
    : x_(other.x_), y_(other.y_), size_(other.size_), kind_(other.kind_), visible_(other.visible_) {
    ++live_;
}
Cursor::~Cursor() noexcept { --live_; }
int Cursor::Live() noexcept { return live_; }

void Cursor::Init(int x, int y, CursorKind kind, int size, bool visible) {
    if (x <= 0 || y <= 0) throw std::invalid_argument("Coordinates must be positive");
    if (kind != CursorKind::Horizontal && kind != CursorKind::Vertical)
        throw std::invalid_argument("Kind must be horizontal or vertical");
    if (size < 1 || size > 15) throw std::invalid_argument("Size must be 1..15");
    x_ = x; y_ = y; kind_ = kind; size_ = size; visible_ = visible;
}
void Cursor::Read() {
    int x, y, size, visible; char kind;
    if (!(std::cin >> x >> y >> kind >> size >> visible))
        throw std::runtime_error("Invalid cursor input");
    if (kind != 'H' && kind != 'h' && kind != 'V' && kind != 'v')
        throw std::invalid_argument("Enter H or V for cursor kind");
    if (visible != 0 && visible != 1) throw std::invalid_argument("Visibility must be 0 or 1");
    Init(x, y, kind == 'H' || kind == 'h' ? CursorKind::Horizontal : CursorKind::Vertical,
         size, visible == 1);
}
void Cursor::Display() const { std::cout << toString() << '\n'; }
std::string Cursor::toString() const {
    std::ostringstream out;
    out << "x=" << x_ << ", y=" << y_ << ", kind="
        << (kind_ == CursorKind::Horizontal ? "horizontal" : "vertical")
        << ", size=" << size_ << ", visible=" << std::boolalpha << visible_;
    return out.str();
}
void Cursor::ChangeX(int x) { Init(x, y_, kind_, size_, visible_); }
void Cursor::ChangeY(int y) { Init(x_, y, kind_, size_, visible_); }
void Cursor::ChangeKind(CursorKind kind) { Init(x_, y_, kind, size_, visible_); }
void Cursor::ChangeSize(int size) { Init(x_, y_, kind_, size, visible_); }
void Cursor::MoveBy(int dx, int dy) {
    long long x = static_cast<long long>(x_) + dx, y = static_cast<long long>(y_) + dy;
    if (x < 1 || y < 1 || x > std::numeric_limits<int>::max() || y > std::numeric_limits<int>::max())
        throw std::out_of_range("Move would leave positive int coordinate range");
    Init(static_cast<int>(x), static_cast<int>(y), kind_, size_, visible_);
}
void Cursor::Hide() { visible_ = false; }
void Cursor::Restore() { visible_ = true; }
bool Cursor::equal(const Cursor& other) const {
    return x_ == other.x_ && y_ == other.y_ && kind_ == other.kind_
        && size_ == other.size_ && visible_ == other.visible_;
}

Cursor Cursor::operator+(const CursorOffset& offset) const {
    Cursor result(*this);
    result.MoveBy(offset.dx, offset.dy);
    return result;
}
Cursor& Cursor::operator+=(const CursorOffset& offset) {
    MoveBy(offset.dx, offset.dy);
    return *this;
}
bool Cursor::operator==(const Cursor& other) const { return equal(other); }
bool Cursor::operator!=(const Cursor& other) const { return !equal(other); }
