# alignment

## alignof

alignof function is a compile-time operator.

    alignof(int)    // 4 on x86-64
    alignof(double) // 8
    alignof(char)   // 1
    alignof(bool)   // 1

Using a car, parking space, and a parking lot analogy:
Alignment means where the data (car) is allowed to park.
Sizeof is the size of the data (car).
Size is how many bytes the data occupies.

## alignof of struct

For a struct, alignof is the largest alignment among its members.

    struct S { char c; };           // alignof 1, sizeof 16
    struct T { char c; double d; }; // alignof 8, sizeof 16

sizeof a struct is always a multiple of the struct's alignof.

`




