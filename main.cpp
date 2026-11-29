#include "cursor.h"
#include <climits>
#include <iostream>
#include <stdexcept>

void Require(bool value) {
    if (!value) throw std::logic_error("Self-check failed");
}
template<class Action>
void RequireRejected(Action action) {
    bool rejected = false;
    try { action(); }
    catch (const std::exception&) { rejected = true; }
    Require(rejected);
}

void CheckLifecycle() {
    const int before = Cursor::Live();
    {
        Cursor initial;
        Cursor value(10, 5, CursorKind::Horizontal, 3);
        Cursor copy(value);
        Require(Cursor::Live() == before + 3 && copy == value);
        Require(initial.x() == 1 && initial.y() == 1 && initial.size() == 1);
        std::cout << "Default constructor: " << initial.toString() << '\n';
        std::cout << "Parameter constructor: " << value.toString() << '\n';
        std::cout << "Copy constructor: " << copy.toString() << '\n';
        copy.ChangeX(11);
        Require(copy != value && value.x() == 10);
    }
    Require(Cursor::Live() == before);
    std::cout << "Constructors and destructor: PASS\n";
}

void SelfCheck() {
    Cursor original(10, 5, CursorKind::Horizontal, 3);
    Cursor shifted = original + CursorOffset{4, -2};
    Require(shifted.x() == 14 && shifted.y() == 3);
    Require(original.x() == 10 && original.y() == 5 && original != shifted);
    Require((original + CursorOffset{0, 0}) == original);
    Cursor& reference = (original += CursorOffset{-3, 6});
    Require(&reference == &original && original.x() == 7 && original.y() == 11);
    original.Hide();
    shifted = original + CursorOffset{1, 0};
    Require(!shifted.visible() && shifted.kind() == original.kind());
    Require(shifted.size() == original.size());
    Cursor snapshot(original);
    original.Restore();
    Require(original != snapshot);
    original.Hide();
    Require(original == snapshot);
    original.ChangeKind(CursorKind::Vertical);
    Require(original != snapshot);
    original.ChangeKind(snapshot.kind());
    original.ChangeSize(15);
    Require(original != snapshot);

    Cursor atomic(5, 5, CursorKind::Vertical, 15, false);
    const Cursor unchanged(atomic);
    RequireRejected([&] { atomic += CursorOffset{1, -5}; });
    Require(atomic == unchanged);
    RequireRejected([&] { atomic += CursorOffset{INT_MIN, 0}; });
    Require(atomic == unchanged);
    Cursor edge(INT_MAX, INT_MAX, CursorKind::Horizontal, 1);
    const Cursor last(edge);
    RequireRejected([&] { edge += CursorOffset{1, 0}; });
    Require(edge == last);
    const int before = Cursor::Live();
    RequireRejected([&] { Cursor invalid = edge + CursorOffset{0, 1}; (void)invalid; });
    Require(Cursor::Live() == before && edge == last);
    RequireRejected([&] { atomic.ChangeSize(0); });
    RequireRejected([&] { atomic.ChangeSize(16); });
    RequireRejected([&] { atomic.ChangeKind(static_cast<CursorKind>(99)); });
    Require(atomic == unchanged);
    std::cout << "Offsets, equality, validation and atomic updates: PASS\n";
}

int main() {
    try {
        CheckLifecycle();
        SelfCheck();
        Cursor cursor;
        std::cout << "Enter x y H/V size visible(0/1): "; cursor.Read();
        std::cout << "Input: "; cursor.Display();
        const Cursor initial(cursor);
        const Cursor shifted = cursor + CursorOffset{4, -2};
        std::cout << "Copy + (4,-2): " << shifted.toString() << '\n';
        std::cout << "Original unchanged: " << std::boolalpha << (cursor == initial) << '\n';
        cursor += CursorOffset{-3, 6};
        std::cout << "After += (-3,6): " << cursor.toString() << '\n';
        cursor.Hide();
        std::cout << "Hidden: " << cursor.toString() << '\n';
        cursor.Restore(); cursor.ChangeKind(CursorKind::Vertical); cursor.ChangeSize(15);
        cursor.ChangeX(20); cursor.ChangeY(30);
        std::cout << "Restored and changed: " << cursor.toString() << '\n';
        std::cout << "cursor != initial: " << (cursor != initial) << '\n';
        try { cursor += CursorOffset{0, -30}; }
        catch (const std::exception& error) {
            std::cout << "Expected error: " << error.what() << '\n';
        }
        Require(cursor.x() == 20 && cursor.y() == 30);
        std::cout << "Self-checks: PASS\n";
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
