#include "Game.h"
#include "ClassDeckAdapter.h"
#include "ObjectDeckAdapter.h"
#include "prettyPrint.h"
#include <windows.h>
#include <iostream>
#include <random>

int main() {
    // UTF-8 для консоли Windows
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::ios_base::sync_with_stdio(false);
    std::cout.tie(nullptr);

    //Демонстрация адаптеров
    {
        std::mt19937 rng((unsigned)time(nullptr));
        ClassDeckAdapter classAdapter;
        classAdapter.generate52();
        classAdapter.shuffle(rng);

        ObjectDeckAdapter objectAdapter(classAdapter);

        std::cout << "=== Adapter demo ===\n";
        prettyPrint(classAdapter);
        prettyPrint(objectAdapter);
        std::cout << "====================\n\n";
    }

    Game g;
    g.start();
    return 0;
}

