# CIS-277 Assignment 7: Alphabetical Campus Directory

## Student

Robeul Nadem

## Design

### Initial plan

I prepared this plan with help from ChatGPT before implementation.

I will use merge sort to divide the records into smaller ranges, sort those ranges, and merge them back together. Empty ranges and ranges with one record will return without changes.

I will compare location names first using case-sensitive string order. If the names match, I will compare room IDs and place the smaller ID first.

I will use one reusable temporary vector and copy whole records so each ID stays with its location. When both comparison keys are equal, I will take the left record first. After one range runs out, I will copy any remaining records from the other range.

### Prediction before running

```text
11 Cafeteria
24 Computer Lab
10 Library
31 Library
17 Tutoring
```

The two Library records have the same name, so ID 10 comes before ID 31.

### Implementation and source

I adapted the merge-sort example supplied in the assignment. I changed it to sort RoomRecord objects instead of numbers and added a comparison using location first and numeric ID second.

The implementation uses one reusable buffer. The two remaining-record while loops copy any records left after one run is exhausted. The final loop copies the merged range back into the caller's vector.

I used the supplied CampusSort.h and kept the public tests unchanged. No library sorting or merging algorithms perform the sorting steps.

## How to Compile

Run these commands from the project folder.

Compile the demonstration:

```bash
clang++ -std=c++23 -Wall -Wextra -pedantic main.cpp CampusSort.cpp -o directory_demo
```

Compile the student tests:

```bash
clang++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp CampusSort.cpp -o student_tests
```

## How to Run

Run the demonstration:

```bash
./directory_demo
```

Run the student tests:

```bash
./student_tests
```

Run the public validator:

```bash
CXX=clang++ python3 validate.py
```

## Tests and Results

Each student test checks the vector length and both fields of every output record.

1. Five-record example:
   Input IDs were 24, 31, 17, 10, 11 with the assignment's location names.
   Expected output was 11 Cafeteria, 24 Computer Lab, 10 Library, 31 Library, 17 Tutoring.
   Actual: all records matched. PASS.

2. Empty vector:
   Expected an empty result.
   Actual: remained empty. PASS.

3. One room:
   Input was 7 Science Lab.
   Expected the same record.
   Actual: unchanged. PASS.

4. Already sorted input:
   Input was the sorted five-record example.
   Expected no changes.
   Actual: all records remained in order. PASS.

5. Reverse-sorted input:
   Input IDs were 17, 31, 10, 24, 11 with their original names.
   Expected the sorted five-record example.
   Actual: all records matched. PASS.

6. Empty names and ID zero:
   Input was (8, "Library"), (5, ""), (0, ""), (2, "Library"), (4, "Art").
   Expected (0, ""), (5, ""), (4, "Art"), (2, "Library"), (8, "Library").
   Actual: all records matched. PASS.

7. Case-sensitive names and spaces:
   Input was (4, "library"), (3, "Library Annex"), (2, "Library"), (1, " Library").
   Expected ID order was 1, 2, 3, 4, with every original name preserved.
   Actual: all records matched. PASS.

8. Numeric ID tie-break:
   Input IDs were 100, 20, 3, all named Office.
   Expected ID order was 3, 20, 100.
   Actual: all records matched. PASS.

All student tests passed. The displayed demonstration output matched the predicted sorted records.

The public validator passed using:

```bash
CXX=clang++ python3 validate.py
```

It exited with code 0. No implementation corrections were needed after the reported tests.

## Analysis Questions

### 1. Trace one merge step

Before the final merge of the sample, the two sorted runs are:

```text
Left:
24 Computer Lab
31 Library

Right:
11 Cafeteria
10 Library
17 Tutoring
```

The merge makes these choices:

1. Compare Computer Lab with Cafeteria. Take 11 Cafeteria from the right.
2. Compare Computer Lab with Library. Take 24 Computer Lab from the left.
3. Compare the two Library records. Take ID 10 from the right because 10 is smaller than 31.
4. Compare Library with Tutoring. Take 31 Library from the left.
5. The left run is empty. Copy the remaining 17 Tutoring from the right.

The merged result is:

```text
11 Cafeteria
24 Computer Lab
10 Library
31 Library
17 Tutoring
```

Each choice takes the smaller front record from two already sorted runs. Once one run ends, the other run's remaining records are already ordered.

### 2. Explain the tie and stability

With a location-only comparison, a stable sort would keep equal names in their original order. If Library ID 31 arrived before Library ID 10, a stable sort would keep 31 first.

Merge sort guarantees this when merging chooses the left record on equal names. My merge structure would provide that behavior if its comparison were changed to location only and still chose the left record on equality.

The submitted comparison uses both location and ID. The Library records are therefore not equal comparison keys: ID 10 is smaller than ID 31, so 10 comes first.

### 3. Account for the cost

Merge sort uses O(n log n) record comparisons in the worst case.

The recursive calls divide ranges approximately in half, giving O(log n) levels. Across each level, the merge loops process O(n) records. The leftover-copy loops and copy-back loop also do linear work per level.

The implementation allocates one buffer of n records, using O(n) extra record slots. Recursion adds O(log n) stack space. Total auxiliary space is O(n).

These bounds count a record comparison as one operation, as requested. Actual string comparisons and copies also depend on the lengths of the location names.

### 4. Connect to Assignment 6

Looking up a room ID is useful when someone already knows the room number and wants its location quickly.

Hash-bucket order is based on the hash calculation, not alphabetical order. It can place unrelated names together and make browsing difficult.

Sorting a snapshot gives visitors an alphabetical directory without changing the dictionary's lookup organization.

## AI Use

I used ChatGPT to help draft the plan, adapt the assignment's merge-sort example, write the demonstration and tests, and prepare the README.

I kept the suggested merge-sort structure without major algorithm changes. One design choice was to compare numeric IDs when location names match. The Office test with IDs 100, 20, and 3 checked that the result was numeric order: 3, 20, 100.

I verified the code by compiling in C++23 mode, checking the displayed sorted example, and running the student tests and public validator. The tests compared whole records, not just IDs.

I learned that stability preserves the original order only when the comparison keys are equal. The assignment's ID tie-break intentionally puts Library ID 10 before ID 31. I still need practice tracing the recursive splits and merge steps.