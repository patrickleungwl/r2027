# cache lines

The cache never loads one byte, it loads 64 bytes (a cache line) at a time. 

Let's say the cpu read cannot find an INT in L1 cache, a cache miss. 
The cpu fetches from the L2 cache into L1 cache, a cache line of INTs
so the first INT read cost 15ns (L2->L1) but the next 15 INTs are read 
from L1, <10ns each.

To check cache line size, run in linux- 

    getconf LEVEL1_DCACHE_LINESIZE
    64

## cache coherence and MESI

Every core keeps its own copy of data.
MESI: Modified, Exclusive, Shared, Invalid

Every core has private L1 and L2 caches.
L3 is shared.

    -------------       -------------
    core 0              core 1
    L1+L2 private       L1+L2 private
    x = 5               x = 5
    -------------       -------------

    ---------------------------------
    L3 shared by all cores
    x = 5
    ---------------------------------

    ---------------------------------
    RAM    
    x = 5
    ---------------------------------


## problem starts when one core updates memory

Let's say core 0 updates x => 6.
A write on one core makes the other copy stale.

**Cache Coherence** means for all cache lines, 
all cores must agree on the same value.

**MESI protocol** enforces cache coherence.


## here is the protocol

Every cache line in every private L1/L2 cache carries 2 bit of state.

*Modified* means it has newer data than L3/RAM.

*Exclusive* means it has the only copy same as L3/RAM.  Other cores ?

*Shared* means several cores have the same value, same as L3/RAM.  
    So it is read-only.

*Invalid* means there is no usable copy, so much fetch from L3/RAM.


## read/update/share steps

At the start, neither c0 and c1 has x.  
c0 reads x from L3/RAM.
x in c0 is Exclusive.

c0 writes x to 6.
x in c0 goes from Exclusive to Modified.

c1 reads x. 
c0 answers with a cache to cache transfer.
x in c0 goes from Exclusive to Shared.
x in c1 goes from Invalid   to Shared.

c1 writes x to 7.
c1 tells c0 to invalidate, wait for ACK.
x in c0 goes from Shared to Invalid.
x in c1 goes from Shared to Modified.


## how MESI protocol works

the writer always tells the other cores to invalid (if they have the same 
cache line).


Local state     Write Cost  What happens
------------    ----------- --------------------------------------------------

Modified        free        hit L1, the cache line is already owned and dirty

Exclusive       free        no other private caches use this data,
                            nothing else happens

Shared          send        require other cores' L1/L2 to become Invalid
                invalidate  wait for every cores' ACKs
                            Local state becomes Modified.

Invalid         RFO         read for ownership, fetch the cache line,
                            and invalidate other cores' L1/L2



Local state     Read Cost   What happens
------------    ----------- --------------------------------------------------

Modified        free        hit L1, no traffic

Exclusive       free        hit L1, no traffic

Shared          free        hit L1, no traffic

Invalid         transfer    read from another cache or from RAM
                            holders of same cache line go to Shared state


## conclusion

The expensive update paths are when another core holds the same data/cache line
from main RAM.

Then one update in one core requires a invalidate-request-ACK round-trip. 


## ping pong scenario

    -------------       -------------
    core 0              core 1
    L1+L2 private       L1+L2 private
    x = 5               x = 5
    -------------       -------------

Line x;                 // both cores start Invalid
read(x, 0);             // c0 Invalid -> Exclusive
write(x, 0);            // c0 Exclusive -> Modified
read(x, 1);             // c0 Modified -> Shared, c1 Invalid -> Shared
write(x, 1);            // c0 Shared -> Invalid, c1 Shared -> Modified
while (true) {
    write(x, 0);        // two writers
    write(x, 1);        // 
}

In the loop, each core's write finds the cache line invalid,
and modified on the other core.  The writing core request for ownership,
(probably read-transfer from another core) and invalidate the other
cores state.


## false sharing

False sharing is when two un-related variables sit on the same cache line
(a ring buffer's head and tail for example).  Two threads modify the head and 
tail 

## true sharing and cache-line bouncing

True sharing is when there is one writer to a variable and many legitimate 
readers on other cores- say reading the head variable in a shared ring buffer.

Each time the writer updates the head, it must send invaliate requests to 
all other cores, wait for all cores to ACK, then update. 

The reading cores on the following read- mut 

Example:
In the true sharing problem and the MESI protocol, when one core upates a
variable (say a ring buffer's head variable), it first invalidates all other
cores with the same head in their L1/L2 caches.  The writer core then waits for
all the other cores to ACK.  Then it updates the head variable- its cache line
becomes Modified.  All other cores' cache lines are Invalid.  

What happens when the other cores try to read the head variable? 
It would read from the writer core- flip the cache line of both the writer core
and its own- to Shared.  


## split cache lines

If two threads do work on the same cache line, that could be trouble.

Example here splits two counters over two cache lines to avoid sharing 
variables in L1/L2 that require invalidation/bouncing.

    struct alignas(64) counter { std::atomic<std::uint64_t> n{0}; };
    Counter mine[2];        // two lines, one writer each

    auto work = [&](int id) {
        for (int i=0; i<iter; ++i) {
            mind[id].n.fetch_add(1, std::memory_order_relaxed);
        }
    };

    std::thread a(work,0), b(work,1);   // zero coherence traffic
    // separate cache lines, no need for invalidation/refetch


## coherence traffic vs locks

Coherence traffic is in the hardware, for keeping private caches across
all cores in sync.  This is not visible in the source code.

It can stall the core, but never blocks a thread. 

Lock free code still pays for the cost.



topic           coherence traffic       software lock
------------    ------------------      ----------------
where           the cpu                 in the code

visible?        no                      yes, std::mutex, lock_guard

scope           one 64 byte cache line  begin and end of lock scope

worst case      stalls the core         blocks

cost            tens of ns              20ns when no other threads contend
                                        microseconds possibly

lock free code  still pays              none

how to see it   perf c2c                profiler

















