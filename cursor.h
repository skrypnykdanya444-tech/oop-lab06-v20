#pragma once
#include <string>

enum class CursorKind { Horizontal, Vertical };
struct CursorOffset { int dx, dy; };

#if defined(_WIN32) && defined(CURSOR_DLL)
# if defined(CURSOR_EXPORTS)
#  define CURSOR_API __declspec(dllexport)
# else
#  define CURSOR_API __declspec(dllimport)
# endif
#else
# define CURSOR_API
#endif

class CURSOR_API Cursor {
    int x_ = 1, y_ = 1, size_ = 1;
    CursorKind kind_ = CursorKind::Horizontal;
    bool visible_ = true;
    static int live_;
public:
    Cursor() noexcept;
    Cursor(int x, int y, CursorKind kind, int size, bool visible = true);
    Cursor(const Cursor& other) noexcept;
    Cursor& operator=(const Cursor&) = default;
    ~Cursor() noexcept;
    static int Live() noexcept;
    void Init(int x, int y, CursorKind kind, int size, bool visible = true);
    void Read();
    void Display() const;
    std::string toString() const;
    void ChangeX(int x);
    void ChangeY(int y);
    void ChangeKind(CursorKind kind);
    void ChangeSize(int size);
    void MoveBy(int dx, int dy);
    void Hide();
    void Restore();
    bool equal(const Cursor& other) const;
    int x() const { return x_; }
    int y() const { return y_; }
    CursorKind kind() const { return kind_; }
    int size() const { return size_; }
    bool visible() const { return visible_; }
    Cursor operator+(const CursorOffset& offset) const;
    Cursor& operator+=(const CursorOffset& offset);
    bool operator==(const Cursor& other) const;
    bool operator!=(const Cursor& other) const;
};
