#include "CampusSort.h"

#include <cassert>
#include <cstddef>
#include <iostream>

using namespace std;

void check(const char *label,
           vector<RoomRecord> rooms,
           const vector<RoomRecord> &expected)
{
    sortRooms(rooms);

    assert(rooms.size() == expected.size());

    // Check both fields, not just the IDs.
    for (size_t i = 0; i < expected.size(); i++)
    {
        assert(rooms[i].id == expected[i].id);
        assert(rooms[i].location == expected[i].location);
    }

    cout << "PASS: " << label << '\n';
}

int main()
{
    vector<RoomRecord> expected = {
        {11, "Cafeteria"},
        {24, "Computer Lab"},
        {10, "Library"},
        {31, "Library"},
        {17, "Tutoring"}};

    check(
        "five-record example",
        {{24, "Computer Lab"},
         {31, "Library"},
         {17, "Tutoring"},
         {10, "Library"},
         {11, "Cafeteria"}},
        expected);

    check("empty vector", {}, {});

    check(
        "one room",
        {{7, "Science Lab"}},
        {{7, "Science Lab"}});

    check("already sorted input", expected, expected);

    check(
        "reverse-sorted input",
        {{17, "Tutoring"},
         {31, "Library"},
         {10, "Library"},
         {24, "Computer Lab"},
         {11, "Cafeteria"}},
        expected);

    check(
        "empty names and ID zero",
        {{8, "Library"},
         {5, ""},
         {0, ""},
         {2, "Library"},
         {4, "Art"}},
        {{0, ""},
         {5, ""},
         {4, "Art"},
         {2, "Library"},
         {8, "Library"}});

    check(
        "case-sensitive names and spaces",
        {{4, "library"},
         {3, "Library Annex"},
         {2, "Library"},
         {1, " Library"}},
        {{1, " Library"},
         {2, "Library"},
         {3, "Library Annex"},
         {4, "library"}});

    check(
        "numeric ID tie-break",
        {{100, "Office"},
         {20, "Office"},
         {3, "Office"}},
        {{3, "Office"},
         {20, "Office"},
         {100, "Office"}});

    cout << "All student tests passed.\n";
    return 0;
}