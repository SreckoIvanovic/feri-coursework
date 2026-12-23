#include "LinearQueue.h"
#include "Thermometer.h"

template <typename T>
void fillDefault(LinearQueue<T>& queue, int n) {
    for (int i = 0; i < n; ++i) {
        queue.add(T());
    }
}

// Specijalizacija funkcije fillDefault za int
// Ne koristi podrazumevani konstruktor, vec generise nasumicne brojeve
template <>
void fillDefault<int>(LinearQueue<int>& queue, int n) {
    std::srand(std::time(nullptr)); // inicijalizacija generatora
    for (int i = 0; i < n; ++i) {
        queue.add(std::rand() % 100); // broj izmedju 0 i 99
    }
}

int main() {
    try {
        // Testiranje sa int
        LinearQueue<int> intQueue;
        fillDefault(intQueue, 5);
        std::cout << "intVrsta: " << intQueue.toString() << std::endl;
        std::cout << "Prvi element: " << intQueue.element() << std::endl;
        std::cout << "Najvecji: " << intQueue.getMax() << std::endl;
        intQueue.remove();
        std::cout << "Po odstranitvi: " << intQueue.toString() << std::endl;

        std::cout << std::endl;

        // Testiranje sa float
        LinearQueue<float> floatQueue;
        fillDefault(floatQueue, 3);
        std::cout << "floatVrsta: " << floatQueue.toString() << std::endl;
        std::cout << "Prvi element: " << floatQueue.element() << std::endl;
        std::cout << "Najvecji: " << floatQueue.getMax() << std::endl;

        std::cout << std::endl;

        // Testiranje sa Point
        LinearQueue<Point> pointQueue;
        fillDefault(pointQueue, 4);              // doda (1,1), (2,2), ...
        pointQueue.add(Point(10, 10));           // dodajemo najdalju tacku
        std::cout << "pointVrsta: " << pointQueue.toString() << std::endl;
        std::cout << "Prvi element: " << pointQueue.element() << std::endl;
        std::cout << "Najbolj oddaljena tocka: " << pointQueue.getMax() << std::endl;
    } catch (const std::out_of_range& e) {
        // Hvatamo izuzetke ako se desi da se pristupi praznoj vrsti
        std::cerr << "Izjema: " << e.what() << std::endl;
    }


    try {
        LinearQueue<Thermometer> queue;
        queue.add(Thermometer("A", 0.0f, 50.0f, 100));
        queue.add(Thermometer("B", -20.0f, 20.0f, 90));
        queue.add(Thermometer("C", 10.0f, 70.0f, 95)); // razlika 60
        queue.add(Thermometer("D", 5.0f, 25.0f, 80));

        std::cout << "Termometri v redu:\n" << queue.toString() << "\n";
        std::cout << "Termometer z najvecjo razliko: " << queue.getMax() << "\n";
    } catch (const std::out_of_range& e) {
        std::cerr << "Izjema: " << e.what() << std::endl;
    }

    return 0;
}
