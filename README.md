
# Assignment 6: Dictionary ADT and Hashing

## Student

Tatiana Jara

## Design

### Initial Plan

My plan is to implement a campus room directory using a hash table with separate chaining. Each bucket will contain a vector of key-value pairs.

- Bucket selection: I will use key % bucketCount() to calculate the bucket index.
- Collisions: Different keys with the same bucket index will be stored in the same bucket.
- Search: I will compare the requested key with the keys inside the selected bucket.
- Update: If a key already exists, I will replace its value and return false without increasing the size.
- Deletion: I will remove only the entry with the  matching key, preserving the other entries.
- Entry count: The counter will start at zero. It will increase when a new key is inserted and decrease when an existing key is deleted. Updates and unsuccessful deletions will not change the counter.

The number of buckets will remain fixed.

### Initial Predictions

#### Hash Calculations

| Key | Value | Calculation | Bucket |
| --- | --- | --- | --- |
| 10 | Library | 10 % 7 | 3 |
| 17 | Tutoring | 17 % 7 | 3 |
| 11 | Cafeteria | 11 % 7 | 4 |
| 24 | Computer Lab | 24 % 7 | 3 |

#### Prediction 1: After Four Insertions

```text
Bucket 0: []
Bucket 1: []
Bucket 2: []
Bucket 3: [(10, Library), (17, Tutoring), (24, Computer Lab)]
Bucket 4: [(11, Cafeteria)]
Bucket 5: []
Bucket 6: []
```

Expected size: 4

All four insertions should return true. Keys 10, 17, and 24 collide but remain stored as separate entries.

#### Prediction 2: Update Key 17

```text
Bucket 0: []
Bucket 1: []
Bucket 2: []
Bucket 3: [(10, Library), (17, Math Center), (24, Computer Lab)]
Bucket 4: [(11, Cafeteria)]
Bucket 5: []
Bucket 6: []
```

Expected size: 4

The update should return false because key 17 already exists. Only its value will change.

#### Prediction 3: Delete Key 17

```text
Bucket 0: []
Bucket 1: []
Bucket 2: []
Bucket 3: [(10, Library), (24, Computer Lab)]
Bucket 4: [(11, Cafeteria)]
Bucket 5: []
Bucket 6: []
```

Expected size: 3

The deletion should return true. Keys 10 and 24 should remain in bucket 3.

### Final Implementation

The implementation follows the initial plan using a vector of vectors of key-value pairs.

I adapted the RoomDirectory example from the Week 12 Dictionary ADT and Hashing lesson provided by the instructor.

The main changes were:

- Changed the class name to RoomDictionary.
- Replaced the fixed std::array with a vector of buckets to support different bucket counts.
- Added a constructor to initialize the requested number of buckets.
- Changed put() to return a boolean value.
- Added entryCount_ to track the number of entries.
- Added size() and bucketCount().
- Kept std::optional for lookup results.
- Adapted std::erase_if() to update the entry counter after a successful deletion.

## How to Compile

The program was compiled and tested using GitHub Codespaces with g++ 13.3.0 and C++23.

### Main Program

```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDictionary.cpp -o room_directory
```

### Student Tests

```bash
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDictionary.cpp -o student_tests
```

## How to Run

### Main Program

```bash
./room_directory
```

### Student Tests

```bash
./student_tests
```

### Public Validator

```bash
python validate.py
```

For Windows PowerShell, run the compiled programs using:

```powershell
.\room_directory.exe
.\student_tests.exe
```

## Tests and Results

### Console Demonstration

| Input / Operation | Expected Result | Actual Result | Size | Status |
| --- | --- | --- | --- | --- |
| Initial dictionary | Empty | Empty | 0 | PASS |
| Put 10, Library | true, bucket 3 | true, bucket 3 | 1 | PASS |
| Put 17, Tutoring | true, bucket 3 | true, bucket 3 | 2 | PASS |
| Put 11, Cafeteria | true, bucket 4 | true, bucket 4 | 3 | PASS |
| Put 24, Computer Lab | true, bucket 3 | true, bucket 3 | 4 | PASS |
| Find 17 | Tutoring | Tutoring | 4 | PASS |
| Find 31 | No value | No value | 4 | PASS |
| Put 17, Math Center | false, Math Center | false, Math Center | 4 | PASS |
| Erase 17 | true | true | 3 | PASS |
| Find 17 | No value | No value | 3 | PASS |
| Find 10 | Library | Library | 3 | PASS |
| Find 24 | Computer Lab | Computer Lab | 3 | PASS |
| Erase 17 again | false | false | 3 | PASS |
| Put 17, Advising | true, Advising | true, Advising | 4 | PASS |

All console demonstration results matched the expected results.

### Student Tests

| Test | Input | Expected Result | Actual Result | Status |
| --- | --- | --- | --- | --- |
| 1. Empty dictionary | Find and erase key 99 | No value, false, size 0 | No value, false, size 0 | PASS |
| 2. Classroom sequence | Keys 10, 17, 11, 24 | Correct insertion, lookup, update, deletion and reinsertion | All expected operations verified; final size 4 | PASS |
| 3. Three buckets | Insert 2, 5, 8; erase 5 | Keys 2 and 8 remain, size 2, capacity 3 | Keys 2 and 8 remain, size 2, capacity 3 | PASS |
| 4. Zero and empty string | Key 0 with Reception; key 7 with an empty string | Both entries found; missing key 14 returns no value | Both entries found; missing key 14 returns no value | PASS |
| 5. One bucket | Insert 100, 200, 300; update 200; erase 100 | Keys 200 and 300 remain, size 2, capacity 1 | Keys 200 and 300 remain, size 2, capacity 1 | PASS |
| 6. Independent objects | Insert key 10 into two dictionaries; erase from the first | First size 0, second size 1; second value unchanged | First size 0, second size 1; second value unchanged | PASS |

### Changed-Input Case

I tested a dictionary with only one bucket using keys 100, 200, and 300.

Prediction:

All three keys will map to bucket 0 because every key modulo 1 is zero.

Updating key 200 to Research Lab should return false and keep the size at 3.

Deleting key 100 should return true and leave keys 200 and 300 in the dictionary with a final size of 2.

Actual result:

The student test passed. All three entries were stored in the same bucket, the update preserved the entry count, and deleting key 100 preserved the other two entries.

The bucket count remained fixed at 1.

**Result:** 6/6 student tests passed.

### Public Validator Output

Command:

```bash
python validate.py
```

Actual output:

```text
94/94 public checks passed
```

Result: PASS

The supplied public tests were kept separate from the student tests.

## Analysis Questions

### 1. Which of the four classroom keys collide with 7 buckets? Show their hash calculations. Explain why that differs from inserting key 17 twice.

- 10 % 7 = 3
- 17 % 7 = 3
- 11 % 7 = 4
- 24 % 7 = 3

Keys 10, 17, and 24 collide because they share bucket 3. Inserting key 17 twice is different because it updates an existing value without increasing the size.

### 2. Explain how deleting 17 preserves 10 and 24 in your chaining implementation. Point to the relevant code.

In RoomDictionary.cpp, erase() uses std::erase_if() with the following condition:

```cpp
return entry.first == key;
```

Only the entry with key 17 matches this condition. Keys 10 and 24 remain in the bucket, and the entry count decreases from 4 to 3.

### 3. For a separate table with 7 slots and linear probing, insert keys 10, 17, 11, and 24 in that order. Draw slots 0–6. Delete 17 using a tombstone. Trace the slot numbers checked while looking up 24 and explain why lookup continues through the tombstone. This question is a written trace, not a second implementation.

| Key | Slots Checked | Final Slot |
| --- | --- | --- |
| 10 | 3 | 3 |
| 17 | 3, 4 | 4 |
| 11 | 4, 5 | 5 |
| 24 | 3, 4, 5, 6 | 6 |

After insertion:

```text
Slot:  0      1      2      3   4   5   6
Key:   Empty  Empty  Empty  10  17  11  24
```

After deleting 17:

```text
Slot:  0      1      2      3   4          5   6
Key:   Empty  Empty  Empty  10  Tombstone  11  24
```

Finding key 24: 3 -> 4 -> 5 -> 6.

The search continues through the tombstone because stopping at slot 4 would incorrectly report that key 24 is missing.

### 4. Compute the load factor after the four original insertions using alpha = entries / buckets. State the expected cost of put/find/erase with a well-distributed hash and controlled load factor, and the worst case when keys all collide. Explain how that applies to this fixed-capacity table as more entries are added. Include time bounds for size and bucketCount and O(n + m) table space, with n entries and m buckets.

Load factor:

alpha = n / m = 4 / 7 = 0.57 (approximately)

| Operation | Expected Time | Worst Case |
| --- | --- | --- |
| put() | O(1) amortized | O(n) |
| find() | O(1) | O(n) |
| erase() | O(1) | O(n) |
| size() | O(1) | O(1) |
| bucketCount() | O(1) | O(1) |

With a well-distributed hash function, bucket searches take expected O(1 + alpha) time, which is O(1) when the load factor is controlled.
When all keys collide, operations may need to examine all n entries. Since the bucket count is fixed, adding more entries increases the load factor and can make operations slower.
The size() method returns the entry counter, and bucketCount() returns the outer vector size.
Space complexity: O(n + m), where n is the number of entries and m is the number of buckets, using the standard table-storage model.
These bounds assume constant-cost key comparisons and stored-value operations.

## AI Use

I used ChatGPT to understand hashing and collisions, adapt the classroom example, and assist with the tests and documentation.

I kept the instructor's header and adapted std::erase_if() to remove only the matching key. The three-bucket test confirmed that deleting key 5 preserved keys 2 and 8.

I learned that different keys can share a bucket, while a repeated key updates its existing value without increasing the size. I verified the program in GitHub Codespaces, where all 6 student tests and 94 public checks passed.
