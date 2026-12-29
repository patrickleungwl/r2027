# mask trick

For ring buffers, we need the head/tail indices to wrap around the buffer. 
The old way uses mod operation- but that is superslow. 

Use a binary AND operation in place of the mod. 
But the buffer size must be a power of 2. 


Let's say we write to head,  read from tail.


Example

    N=8

    0 1 2 3 4 5 6 7
      T           H       

Let's say H is at 7.  And we write one more, we need to wrap around to 0.
The binary mask is Capacity-1 = 8-1 = 7 or 0x0111.

Steps

    H=7
    ++H => 8
    8 & mask 

        1000
        0111
        ====
        0000

So the H goes back to index 0.


## O2 optimisation

At O2 optimisation, if capacity N is a compile time constant, then the compiler
would turn mod % operation into a binary AND operation automatically.

