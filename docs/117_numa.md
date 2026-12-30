# numa nodes

## uma = uniformed memory access

All cpus/cores share the sam physical memory.  Access time is uniform/equal
for all cores.  

    cpu1    cpu2   cpu3   cpu4
     |       |      |      |
           system bus
             |
             |  single memory controller
             |
        shared memory RAM

The problem here is the memory fetch time slowed down by the single system 
bus- only one core can do a fetch at a time. 

## non-uniformed memory access

A NUMA node is a set of cores with its own L3 cache memory.

Each core has its own L1 and L2 cache.
Each node (a set of cores) has its own L3 cache.


       node 0  <------->  node 1

     c1      c2        c3     c4
     |       |         |      |
     memory            memory
     controller        controller
         |                |
       local            local
       RAM              RAM

The RAM on node 0 and node 1 hold different phyiscal memory addresses.


The nodes are connected via high speed Infinity Fabric.

Cpus on remote notes requesting access to memory across nodes
take longer than local nodes.

Remote memory requires inter-socket link- UPI. 


## linux commands

**lscpu** shows the cores inside each NUMA node.

    lscpu | grep -E 'Socket|NUMA'

**numactl** shows the physical RAM per node, not L1/L2/L3,
and the physical distances between nodes.

    numactl --hardware

A distance of 10 is local.  A remote note distance of 21 means 2.1x the time 
of accessing the RAM in the local node. 

**numactl** can force a process to run and use memory on specific NUMA nodes.

    numactrl --cpunodebind=0 --membind=0 my_process
    numactrl --cpunodebind=0 --membind=1 my_process  // this would be 2x slower


**numastat** 

counts how many memory access go to remote node.
Want as low as possible.


## problem scenario

If a process is 40% slower than same process on another twin box- 
what's the problem.

NUMA placement.  A process can be pinned to socket 0 but the memory 
was allocated on socket 1 (another NUMA node)- so every memory read 
misses- and remote memory access is 2x slower.  

To see how much of a process's memory sits on each node. 
If the process runs on node 0 but the memory comes from node 1, 
this would prove it.

    numastat -p <pid> 

The fix is to start with binding both cpu and memory to the same node.

    numactrl --cpunodebind=0 --membind=0 my_process


## memory timings

    registers   instant         // only a few hundred bytes
    L1 hit      1ns        
    L2 hit      4ns
    L3 hit      10-40ns
    local RAM   100ns           // also called DRAM
    remote RAM  30-00ns         // also called remote NUMA

A Hz is cycles per second.

    Unit        Cycles/second   Time
    -----       --------------  --------------------------------
    1 Hz        1e0 = 1         1 second
    1 kHz       1e3 = 1,000     1 ms
    1 MHz       1e6 = 1,000,000 1 us
    1 GHz       1e9             1 ns
    3 GHz       3e9             1/3 ns






