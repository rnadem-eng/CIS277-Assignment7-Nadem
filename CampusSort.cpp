#include "CampusSort.h"

#include <cstddef>

using namespace std;

namespace
{
    bool leftComesFirst(const RoomRecord &left,
                        const RoomRecord &right)
    {
        if (left.location != right.location)
        {
            return left.location < right.location;
        }

        // Take the left record when both keys are equal.
        return left.id <= right.id;
    }

    void mergeRange(vector<RoomRecord> &rooms,
                    vector<RoomRecord> &buffer,
                    size_t first,
                    size_t last)
    {
        if (last - first < 2)
        {
            return;
        }

        size_t middle = first + (last - first) / 2;

        mergeRange(rooms, buffer, first, middle);
        mergeRange(rooms, buffer, middle, last);

        size_t left = first;
        size_t right = middle;
        size_t output = first;

        // Merge while both ranges have records.
        while (left < middle && right < last)
        {
            if (leftComesFirst(rooms[left], rooms[right]))
            {
                buffer[output] = rooms[left];
                left++;
            }
            else
            {
                buffer[output] = rooms[right];
                right++;
            }

            output++;
        }

        // Copy any records remaining in the left range.
        while (left < middle)
        {
            buffer[output] = rooms[left];
            left++;
            output++;
        }

        // Copy any records remaining in the right range.
        while (right < last)
        {
            buffer[output] = rooms[right];
            right++;
            output++;
        }

        // Copy the merged range back into the caller's vector.
        for (size_t i = first; i < last; i++)
        {
            rooms[i] = buffer[i];
        }
    }
}

void sortRooms(vector<RoomRecord> &rooms)
{
    if (rooms.size() < 2)
    {
        return;
    }

    vector<RoomRecord> buffer(rooms.size());
    mergeRange(rooms, buffer, 0, rooms.size());
}