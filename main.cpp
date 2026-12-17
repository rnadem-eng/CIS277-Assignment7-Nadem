#include "CampusSort.h"

#include <iostream>

using namespace std;

void printRooms(const vector<RoomRecord> &rooms)
{
    for (const RoomRecord &room : rooms)
    {
        cout << room.id << " - " << room.location << '\n';
    }
}

int main()
{
    vector<RoomRecord> rooms = {
        {24, "Computer Lab"},
        {31, "Library"},
        {17, "Tutoring"},
        {10, "Library"},
        {11, "Cafeteria"}};

    cout << "Campus Directory\n\n";

    cout << "Before sorting:\n";
    printRooms(rooms);

    sortRooms(rooms);

    cout << "\nAfter sorting:\n";
    printRooms(rooms);

    return 0;
}