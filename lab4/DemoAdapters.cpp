#include "ClassDeckAdapter.h"
#include "ObjectDeckAdapter.h"
#include "prettyPrint.h"
#include <random>
#include <iostream>

void demoAdapters() {
    std::mt19937 rng((unsigned)time(nullptr));

    // 1) Class adapter: создаём, генерируем и тасуем (поскольку он наследник Deck)
    ClassDeckAdapter classAdapter;
    classAdapter.generate52();
    classAdapter.shuffle(rng);

    // 2) Object adapter: адаптируем существующую колоду (можно использовать classAdapter тоже)
    ObjectDeckAdapter objectAdapter(classAdapter);

    std::cout << "=== Adapter demo ===\n";
    prettyPrint(classAdapter);
    prettyPrint(objectAdapter);
    std::cout << "====================\n\n";
}
