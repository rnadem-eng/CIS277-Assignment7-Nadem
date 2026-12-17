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