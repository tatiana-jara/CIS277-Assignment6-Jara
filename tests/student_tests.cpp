#include "RoomDictionary.h"
#include <cassert>
#include <iostream>

// Test 1: Empty dictionary.
void testEmptyDictionary()
{
    RoomDictionary rooms;

    assert(rooms.size() == 0);
    assert(rooms.bucketCount() == 7);
    assert(!rooms.find(99).has_value());
    assert(rooms.erase(99) == false);
    assert(rooms.size() == 0);

    std::cout << "Test 1: Empty dictionary - PASS\n";
}

// Test 2: Classroom sequence.
void testClassroomSequence()
{
    RoomDictionary rooms;

    assert(rooms.size() == 0);

    assert(rooms.put(10, "Library") == true);
    assert(rooms.size() == 1);

    assert(rooms.put(17, "Tutoring") == true);
    assert(rooms.size() == 2);

    assert(rooms.put(11, "Cafeteria") == true);
    assert(rooms.size() == 3);

    assert(rooms.put(24, "Computer Lab") == true);
    assert(rooms.size() == 4);

    assert(rooms.find(17) == "Tutoring");
    assert(!rooms.find(31).has_value());
    assert(rooms.size() == 4);

    assert(rooms.put(17, "Math Center") == false);
    assert(rooms.find(17) == "Math Center");
    assert(rooms.size() == 4);

    assert(rooms.erase(17) == true);
    assert(!rooms.find(17).has_value());
    assert(rooms.size() == 3);

    assert(rooms.find(10) == "Library");
    assert(rooms.find(24) == "Computer Lab");
    assert(rooms.find(11) == "Cafeteria");
    assert(rooms.size() == 3);

    assert(rooms.erase(17) == false);
    assert(rooms.size() == 3);

    assert(rooms.put(17, "Advising") == true);
    assert(rooms.find(17) == "Advising");
    assert(rooms.size() == 4);
    assert(rooms.bucketCount() == 7);

    std::cout << "Test 2: Classroom sequence - PASS\n";
}

// Test 3: Three buckets and colliding keys.
void testThreeBuckets()
{
    RoomDictionary rooms(3);

    assert(rooms.bucketCount() == 3);

    assert(rooms.put(2, "Office") == true);
    assert(rooms.put(5, "Library") == true);
    assert(rooms.put(8, "Lab") == true);
    assert(rooms.size() == 3);

    assert(rooms.erase(5) == true);
    assert(!rooms.find(5).has_value());

    assert(rooms.find(2) == "Office");
    assert(rooms.find(8) == "Lab");
    assert(rooms.size() == 2);
    assert(rooms.bucketCount() == 3);

    std::cout << "Test 3: Three buckets - PASS\n";
}

// Test 4: Key zero and empty string.
void testZeroAndEmptyString()
{
    RoomDictionary rooms;

    assert(rooms.put(0, "Reception") == true);
    assert(rooms.find(0) == "Reception");

    assert(rooms.put(7, "") == true);

    const auto value = rooms.find(7);

    assert(value.has_value());
    assert(value->empty());
    assert(!rooms.find(14).has_value());
    assert(rooms.size() == 2);

    std::cout << "Test 4: Zero key and empty string - PASS\n";
}

// Test 5: Changed input with one bucket.
void testOneBucket()
{
    RoomDictionary rooms(1);

    assert(rooms.put(100, "Office") == true);
    assert(rooms.put(200, "Science Lab") == true);
    assert(rooms.put(300, "Bookstore") == true);
    assert(rooms.size() == 3);

    assert(rooms.put(200, "Research Lab") == false);
    assert(rooms.find(200) == "Research Lab");
    assert(rooms.size() == 3);

    assert(rooms.erase(100) == true);
    assert(!rooms.find(100).has_value());
    assert(rooms.find(200) == "Research Lab");
    assert(rooms.find(300) == "Bookstore");

    assert(rooms.size() == 2);
    assert(rooms.bucketCount() == 1);

    std::cout << "Test 5: One bucket - PASS\n";
}

// Test 6: Independent dictionary objects.
void testIndependentObjects()
{
    RoomDictionary first;
    RoomDictionary second;

    assert(first.put(10, "Library") == true);
    assert(second.put(10, "Office") == true);

    assert(first.find(10) == "Library");
    assert(second.find(10) == "Office");

    assert(first.erase(10) == true);

    assert(first.size() == 0);
    assert(second.size() == 1);
    assert(second.find(10) == "Office");

    std::cout << "Test 6: Independent objects - PASS\n";
}

int main()
{
    testEmptyDictionary();
    testClassroomSequence();
    testThreeBuckets();
    testZeroAndEmptyString();
    testOneBucket();
    testIndependentObjects();

    std::cout << "\nAll student tests passed.\n";

    return 0;
}
