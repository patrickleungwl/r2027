# deque

A deque is a double-ended queue, O(1) read/write access at both ends.

A deque contains a map of pointers to small blocks of memory: 

    B0 B1 B2
    |   |  |
   __4 |   9___
        |
        5678


The first block- push_front fills the first block from the back. 

push_back fills in slot in last block; if last block is out of slots, create a
new block of slots.

Unlike a vector, a deque never doubles in size when out of memory- 
it only adds a block in front or back.

So elements in a deque stays where it is regardless of how many additional 
adds to the ends, there are no reallocations to push_back.

Also unlike a vector, there is n continuous memory.

std::queue and std::stack uses std::deque.


## performance

operation               time
----------------------  ------------------------------

d[i], front(), back()   O(1)

push_front, push_back   O(1)
pop_front, pop_back

insert/erase at ends    O(1)

insert/erase in middle  O(n)

find                    O(n)    walk element by element

binary_search           O(log n)

std::sort               O(n log n)

size, empty             O(1)


