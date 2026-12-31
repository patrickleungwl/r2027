# atomics memory_order

## atomic

An atomic type guarantees that multiple threads that atomic variable
has no data races.

Two threads updating an atomic integer 100 times is guaranteed to 
end up with 200.


### memory ordering

memory order sets restrictions 
- on compiler and runtime instruction ordering
- update visbility across threads


## atomic operations

store(t, mo)        set atomic variable to t

load(mo)            reads and returns value of atomic variable

operator=           same as store, but mo is the strictest
                    std::memory_order_seq_cst, 
                    and returns the assigned value (used for chaining
                    like a = b = 5

exchange(t, mo)     updates atomic variable to t (read-modify-write)
                    and returns the original value

compare_exchange_strong(t& exp, t desired, mo_success, mo_failure)
compare_exchange_strong(t& exp, t desired, mo_suc_or_fail)
                    bitwise compare exp and only update to desired
                    if match. 

                    the mo_success and mo_failure are memory_orders
                    to use if the comparison fails.



## ordering

Normally on non-atomic variables, there is no means to control 
the order of writes and reads- introducing race conditions and data
races. 


### memory_order_relaxed

Only atomic read/write to that single atomic. 
Two threads can observe updates to different relaxed atomics in 
opposite orders.

### memory_order_seq_cst

Atomic read/write to that single atomic.
Full ordering boundary for other seq_cst operations and also with 
acquire/release.
Two threads observe updates to all seq_cst operations in the same order.


### memory_order_release and memory_order_acquire

release and acquire pairs matching release and acquire operations. 
on the same atomic.

They do not enforce a single total ordering across unrelated atomics. 

*release* and *acquire* on the same atomic establishes a 
happens-before/after chain of events. 

thread 1

    a = 1;
    flag.store(true, std:memory_order_release);

thread 2

    while (!flag.load(std::memory_order_acquire)) {}
    b = a + 1

thread 3

    while (!flag.load(std::memory_order_acquire)) {}
    std::cout << b;


thread 2's acquire synchronizes with thread 1's release.
thread 3's acquire also synchronizes with thread 1's release.


### ring buffer usage

writer runs:

    mask = capacity - 1;    // where capacity is a power of 2

    next_idx = (write_idx + 1) & mask;
    buffer[write_idx] = 123;
    write_idx.store(next_idx, std::memory_order_release);

Another thread's (reader's) acquire read of write_idx cannot see new value
until release.



## std::memory_order_relaxed

**from muse**

Forget ordering.  Just plain atomics...

    std::atomic<int> counter{0}
    counter.fetch_add(1, std::memory_order_relaxed);

Two threads doing this a million times still end up with 
2 million.  No lost updates.  No data races.
relaxed keeps one single atomic thread-safe.

What it does not do - is control update visibility to other threads- 
when other threads can see an update to an atomic variable.

For example- relaxed does not control visibility ordering

    int data = 0;
    std::atomic<bool> ready{false};

    // thread 1
    data = 42;
    ready.store(true, std::memory_order_relaxed);

    // thread 2
    if (ready.load(std::memory_order_relaxed)) {
        std::cout << data;  // could show 0
    }

With relaxed, the cpu or compiler may make ready = true
*before* making data = 42.

*relaxed* is useful only when updating/reading its own variable,
not for controlling orders of other dependent variables/operations.

### release/acquire

    int data = 0;
    std::atomic<bool> ready{false};

    // thread 1
    data = 42;
    ready.store(true, std::memory_order_release);

    // thread 2
    if (ready.load(std::memory_order_acquire) {
        std::cout << data;  // shows 42
    }

**release** means everything above the atomic store is visible to whoever
**acquires** the atomic.  

This creates a one-way bridge, the writer's writes 
cross over to the consumer, in the same order.

Writer writes to the write-idx slot, then bumps up the write-idx
and release it.  This enforces that any reader when acquiring the 
write-idx - **must** see the data in slot.  There is no way around 
this with the release-acquire paradigm. 

When reading, the Reader gets its own read_idx - relaxed because there
is no cross-thread dependency.  But the Reader always acquire the 
write-idx- to see where the writer is.  If the writer is at the same 
place as the read-idx, then there is nothing to read. 

When writing, the Writer gets its own write_idx - relaxed because there
is no cross-thread dependency.  But the Writer always acquire the 
read-idx- to see where the reader is.  If the reader is where I want
to write (the write_idx+1) then the buffer is full, return false. 
Otherwise, write to slot, and store the write_idx+1 with a release
so the reader sees the data in the slot and new write_idx when acquiring
it. 


**seq_cst** means all threads run in one single global order. 

    ready.store(true);      // defaults to seq_cst
    ready.load();           // also seq_cst

release/acquire guarantees ordering between two threads that synchronize.


## what you really need

seq_cst for correctness first. 

then release/acquire (write/read) for the hot-path; usually for 
ring-buffers, it's alreadys hot. 

relaxed for counters or reading indexes.







### weakly ordered CPU

On ARM, memory_order_acquire prevents memory reads and writes in program
order from executing before the acquire load completes.

