# alignment

## caches

register    1 cycle     0.3ns
L1          4 cycles    1ns
L2          12 cycles   4ns
L3          40 cycles   13ns
RAM         300 cycles  100ns


## cache lines

Physical memory --> Page table memory translation --> 
    Virtual memory
    CPU fetches memory in chunks of cache lines, 64 bytes usually

Each fetch grabs all 64 bytes, not just 1 byte that's needed. 

Temporal locality
Spatial locality

A word is 8 bytes.  Modern cpus read memory word by word. 


## alignof

alignof function is a compile-time operator.

    alignof(int)        // 4 on x86-64
    alignof(double)     // 8
    alignof(int32_t)    // 4
    alignof(int64_t)    // 8
    alignof(char)       // 1
    alignof(bool)       // 1

Using a car, parking space, and a parking lot analogy:
Alignment means where the data (car) is allowed to park.
Sizeof is the size of the data (car).
Size is how many bytes the data occupies.

A integer set on mis-aligned space- requires 2 fetches
to read the same integer. 


## alignof of struct

For a struct, alignof is the largest alignment among its members.

    struct S { char c; };           // alignof 1, sizeof 16
    struct T { char c; double d; }; // alignof 8, sizeof 16

sizeof a struct is always a multiple of the struct's alignof.

Use cppinsights.io show padding to see these layouts.




