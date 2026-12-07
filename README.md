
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

## How to Compile

Pending implementation.

## How to Run

Pending implementation.

## Tests and Results

Pending testing.

## Analysis Questions

Pending implementation.

## AI Use

