#include "RoomDictionary.h"
#include <iostream>

void printPut(RoomDictionary& rooms, unsigned key,
              const std::string& value)
{
    bool inserted = rooms.put(key, value);

    std::cout << "Put " << key << " (" << value << ")"
              << " | Bucket: " << key % rooms.bucketCount()
              << " | Returned: " << inserted
              << " | Size: " << rooms.size() << '\n';
}

void printFind(const RoomDictionary& rooms, unsigned key)
{
    const auto value = rooms.find(key);

    std::cout << "Find " << key << ": "
              << value.value_or("No value")
              << " | Size: " << rooms.size() << '\n';
}

void printErase(RoomDictionary& rooms, unsigned key)
{
    bool removed = rooms.erase(key);

    std::cout << "Erase " << key
              << " | Returned: " << removed
              << " | Size: " << rooms.size() << '\n';
}

int main()
{
    RoomDictionary rooms;

    std::cout << std::boolalpha;
    std::cout << "Campus Room Directory\n";
    std::cout << "Bucket count: " << rooms.bucketCount() << '\n';
    std::cout << "Initial size: " << rooms.size() << '\n';

    std::cout << "\n--- Insertions ---\n";
    printPut(rooms, 10, "Library");
    printPut(rooms, 17, "Tutoring");
    printPut(rooms, 11, "Cafeteria");
    printPut(rooms, 24, "Computer Lab");

    std::cout << "\n--- Lookups ---\n";
    printFind(rooms, 17);
    printFind(rooms, 31);

    std::cout << "\n--- Update ---\n";
    printPut(rooms, 17, "Math Center");
    printFind(rooms, 17);

    std::cout << "\n--- Deletion ---\n";
    printErase(rooms, 17);
    printFind(rooms, 17);

    std::cout << "\n--- Collision Preservation ---\n";
    printFind(rooms, 10);
    printFind(rooms, 24);

    std::cout << "\n--- Repeated Deletion ---\n";
    printErase(rooms, 17);

    std::cout << "\n--- Reinsertion ---\n";
    printPut(rooms, 17, "Advising");
    printFind(rooms, 17);

    std::cout << "\nFinal size: " << rooms.size() << '\n';

    return 0;
}
