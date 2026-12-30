# lessons

## how to measure

https://hftadvisory.substack.com/p/what-and-how-to-measure-trading-system

- measure the p99, not the average.  The average gets covered up with good 
times the majority of the day.  The worst cases are the times when you lost 
the most money.  the stale price left hanging. 

- the time starts when the msg arrives at the wire, the incoming door, on 
your machine's NIC, network interface card, and not when the kernel hands the
msg to your MD- after all the jitter, scheduling, kernel copying have been 
removed.

- measure the p99 under heavy loads, not quiet periods

- measure the p99 of the full tick-to-decision flow- from the feed handler
(the MD process), to the risk check, to the strategy, to the gateway. 

- show full histogram, show p99 inside the worst microburst, 
re-measure after every deploy.

### example from OPRA change

OPRA expanded its multicast from 48 to 96 lines in Feb 2024.
Roughly 400 billion msgs per day.
p99 fell from 550us to 55us.

Fixing the tail is the fix.


## measure before refactor

https://hftadvisory.substack.com/p/benchmark-before-you-refactor-a-latency

Obvious benefits for c++: 
close to the metal, lean abstractions, code to assembly
deterministic memory mgmt, RAII
more control of memory allocation

### beware of branch mis-prediction

CMOV means Compare and Move.  
Compare 2 numbers and move the result to another register.

Instead of 

    if (a > b) {
        // do something

this is CMOV

    int select_max(int a, int b) {
        return (a > b) ? a : b;
    }

On paths where the processor predicts with 95% accurancy, a CMOV could
be expensive. 

CMOV is correct for un-predictable branches only 

Belo 75% prediction accuracy, CMOV wins; else stay with if else.


### TLB miss

Walking through a TLB costs.  Meta estaimted 20% of cpu cycles were consumed
by TLB misses on 64 GB prod servers.

Solution attempt is THP - Transparent Huge Pages. 

Not necessarily faster because of a background kernel thread called
khugepaged that scans memory and attempts to coalesce 4KB pages into 2MB pages
thru compaction.  This can cause stalls.

### SPMC seqlock

The desk was routing market data from feed to strategy threads through a
lock-free queue. Lock-free queues are standard infrastructure. The problem was
the topology: one writer, many readers. That is an SPMC pattern
(single-producer, multi-consumer). The queue they were using was designed for
multi-producer scenarios.

This matters because of how cache coherence works at the hardware level. The
MESI protocol governs how cache lines propagate across cores. Every write
operation, and every CAS (compare-and-swap) atomic used inside most
multi-producer queues, forces a cache line through Modified to Invalid to
Shared state transitions. All readers must observe the invalidation and
refetch. In a multi-producer queue with many readers, CAS contention scales
with reader count: each additional reader adds coherence traffic on the shared
cache line.

Seqlocks eliminate this entirely for the SPMC topology. The mechanism is
simple: the writer increments a sequence counter, writes data, increments
again. Readers check the sequence before and after reading; if both reads see
the same even value, the read was clean. Critically, readers issue zero writes.
No CAS. No cache line invalidation. No coherence traffic proportional to reader
count.


## design for cancels

Most market making orders are adds and cancels.  98% of orders are never filled.





