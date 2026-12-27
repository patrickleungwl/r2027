# matching engine

## the challenge

matching engine for one symbol, price-time priority, limit/market/cancel/modify,
1M orders/second sustained (3M burst), 10us p99 ACKs, publish trades and 
book chagnes, deterministic replay, crash recovery with exact book state 
and no double execution.

## basic architecture

There are always two of everything.  One hot (A) and one standby (B).
The whole system is a state machine.

txn-A, a sequencer,
1. receives incoming orders from a client gateway
2. stamps a monotonically increasing sequence number on the order
3. wraps the order as a payload inside its txn message
4. writes the order into its own ring buffer (this is for async persisting)
5. sends the packaged order to txn-B and waits for ack

txn-B, a standby sequencer,
6. receives the packaged order, writes to its own ring buffer
7. acks back to txn-A

txn-A, primary sequencer
8. acks the client, multcast downstream to matching engine MENG


There are trade-offs with every step.

txn-A must be sure txn-B, the backup, has a copy of the order before 
proceding. 

Nothing proceeds until both txn-A and txn-B have a copy of the original client
order.

The waiting on replication to B is definitely the majority of the cost of a
order round-trip on the client's side.

Also, the orders in the txn's cached ring buffers get persisted asynchronously-
more below.


## base data structure

Let's start with the basic data structure- needs to be a circular buffer
centered around yesterday's reference price.  

The number of increment levels should be based on the historcal price moves 
plus some extra headroom space- and round to the power of 2 for fast bitwise
modulo operation ... & (capacity - 1).

Let's use a capacity of 2^4=16

ring buffer index = (price-tick - base-tick) % (capacity - 1)

Then reference price of 100 (example prev close price)- is 
idx = (100-92) % 15 = 8

    H                   1         T
    0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5
   92               ^             107
                    |
           reference price of 100

So let's say the reference price is 100.00, then we have a few price increments
above and below this slot.


## finding next price

Let's say we keep 64-bit uint64_t bits to keep track of whether level has 
orders.

Each bit corresponds to a slot in the ring buffer.

If there is nothing with the same 64-bit word of the current price idx,
then we scan (up or down) the next 64 bit word- meaning the next 64 price
levels- at a time.

TZCNT trailing zero count returns how many consecutive right-most bits are
in an integer, which is the first instance of a 1 looking from the left.

So we can use this to find the exact location of a non-empty level with one
instruction to scan 64 levels instead of checking bit by bit.

    uint64_t cache = 0b.....1000 (bit 3 set)    TZCNT(cache) = 3
    uint64_t cache = 0b.....0001 (bit 0 set)    TZCNT(cache) = 0

In c++,

    #include <bit>
    #include <cstdint>

    uint16_t idx = std::countr_zero(cache);

LZCNT leading zero count returns how many consecutive left-most bits are
in an integer, which is the first instance of a 1 looking from the right.

    #include <bit>
    #include <cstdint>

    uint16_t idx = std::countl_zero(cache);


## price moves 

Let's say each increment here is $1.  If the price moves all the way to 110,
above the current max of 107, we wrap around the ring.  No extra memory space
allocation.  Just reuse un-used slots in the ring that prices have moved away
from.

ring buffer index = (price-tick - base-tick) % (capacity)


    H                   1         T
    0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5
   92               ^             ^
                    100           107

Then price 110 uses idx = (110 - 92) % 16 = 18%16 = 2.

    H                   1         T
    0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5
   92   ^           ^             ^
        |           100           107
        110  

To use the binary move short-cut trick provided by 2^n capacity,

kmask = capacity - 1
delta = price-tick - base-tick
idx = delta & kmask

kmask = 15
delta = 110-92=18
idx = 18 & 15

      10010
    & 01111
    ======= 
         10     = 2 in dec


Of course we check that the slots are truly empty before we shift.


## crash and recovery

A msg sequencer should already handle any orders coming in.  So the sequencer
has a log of all msgs coming in- and should be able to return 

The msg sequencer stamps a sequence number on client orders first, and multicasts
the order.  The gateway acks the client- at the same time, the matching engine
picks up the order into the book.

## journaling

Given that a txn sequencer has a ring buffer cache of incoming orders,
a writer thread drains this ring buffer to NVMe- non-volatile memory express-
NVMe writes a 1 GB/sec.  1 million orders per sec = 1mm x 100 bytes/order
= 100 MB, way within NVMe write capacity.  Also batch write would be fastest.

example of merge sorting 5 GB files with 50K cache- in Computing Pearls book1
fast_float library examples

