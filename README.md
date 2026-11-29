# Лабораторна робота №6 — варіант 20

Створення та використання динамічної бібліотеки C++

На основі Cursor варіанта 20 із лабораторної №4 створити DLL та окремий застосунок-клієнт. Зберегти додатні координати, вид Horizontal/Vertical, розмір 1…15, зміну полів, гасіння й відновлення, Init(), Read(), Display(), toString(), три конструктори, деструктор та оператори +, +=, ==, !=. Продемонструвати функціонал бібліотеки й сформувати звіт. За основу взято проєкт лабораторної роботи №4.

## Збирання і запуск у Windows

Потрібен GCC MinGW-w64 з підтримкою C++14. Додайте каталог `bin` компілятора до `PATH` або передайте його скрипту через параметр `-CompilerDirectory`.

```powershell
.\build.ps1
Get-Content .\input.txt | .\lab06.exe
```

Під час запуску `cursor.dll` має бути поруч із клієнтом, а каталог `bin` MinGW-w64 у `PATH`.

Команди збирання

```text
g++ -std=c++14 -O2 -Wall -Wextra -pedantic -DCURSOR_DLL -DCURSOR_EXPORTS -c cursor.cpp -o cursor.o
g++ -shared cursor.o -Wl,--out-implib,libcursor.dll.a -o cursor.dll
g++ -std=c++14 -O2 -Wall -Wextra -pedantic -DCURSOR_DLL main.cpp -L. -lcursor -o lab06.exe
```

У `input.txt` збережені тестові вхідні дані. Вивід перевіреного запуску збережено в `expected_output.txt`.
