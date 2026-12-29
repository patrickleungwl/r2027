# market data

## design a market data pipeline

MD from 20 exchanges required by 200 strategies.  Minimal jitter. 
No stall.  Gap detection and recovery.  Single point of failure?

## first tip

### 1. get specific requirements.  

Do all strategies need all symbols?  all orders/cancels or just latest prices?
Are strategies on the same machine as the MD?

(Actually MENG is strategy dependent on MD in a way.  If a order on external 
exchange is better than on local exchange, then MENG needs to route order 
outwards...)

### 2. make data estimates

Let's say 100 bytes per market data tick- symbol-id, timestamp, bid-off.
20 exchanges, 100,000 updates per second (**find real data**) is about 
2 million updates x 100 bytes = 200 MG per second. 

But publishing 200 MG individually to 200 strategies would be ridiculous.


## MD processes

One MD process per exchange.  (Actually we dup this.)
We use one MD process per exchange.  If one goes down, it only hurts MD from
one exchange.

Each MD process receives A and B feeds from an exchange.  The process receives
identical updates from both feeds- and takes the first one with latest sequence
number- and discards the slower dup.

The cost is pay for two network paths, two network interfaces- 
but need the redundancy.

## normalization

Each exchanges' feeds are different, as are their symbols and protocols
and price representation- and even binary endian-ness.

Also each exchange either publishes raw transactions- bid/ask orders
and trades.  Some publish aggregated top-of-book feeds. 


## market data feeds

A level 3 market data feed from the exchange contains everything the exchange
has- each order, A stream of orders, cancels, mass cancels.  Everything a 
listener needs to rebuild the same book as appears on the exchange.  Orders 
show up anonymized.

Level 2 market data shows aggregated size per price level.  Cancels show up 
as size reductions and level removals.  

Level 1 market data only has the top-of-book, no book depth or any order details.

## normalizing market data

### consuming

MD process in a firm consumes many market data feeds from all exchanges 
(unless you offload that job to others...) and caches them into a single 
internal house format.

### broadcasting

MD process must then broadcast market data to all strategies, real time.
Jitter is the random variance in market data update delays.

Jitter is like taking the elevator versus running down the stairs. 
We don't know when that elevator arrives- and that random delay causes 
losses- stale prices in the market.

Minimal jitter is like a guarantee on the tail case.  At most how much is your
worst random delay.

### what causes jitter

Page faults, memory cache lookups, interrupts, locks (if you use them).


### requirements

Twenty exchanges all publishing a few million ticks a second during busy periods
could give MD trouble- perhaps massive delays.

Do strategies need every order- or just L2 aggregated market level? 
Or just specific symbols per strategy?

Filtering by message level and symbol can alleviate the problem space 
aggresstively.

A market making strategy might need every order/cancel. 

But a risk computing engine only need the latest price, so if it misses 
price ticks in between, it doesn't matter.

Are the strategies on the same machine as the MD? 
If yes, then shared memory could work. 

---
## the real architecture

If the strategies run on the same machine as the MD, then we only need a 
shared-memory ring buffer.  The MD publishes each normalized message into 
the next slot of a large circular array in memory.  All strategies read 
from this ring buffer. 

If the strategies sit on other machines, the MD would publish to a multicast
group.  The network switches replicate it to every subscribed host.  A MD 
listener on the remote host can copy the msgs to a local shared-memory ring
for stratgies on that machine.

## read here

For a ring buffer, the MD overwrites old slots- even if there are slow 
consumers.  

To publish, write message into slot, then move the head with a release-store.
No reader can see the new head value before the message bytes are visible.
*see atomic release-store in another section*

Consumers busy-poll the head- when the head moves, consumers read the new slot
data.

Consumers run on pinned cores- so the OS cannot move them to another core with 
a cold L1 cache. 

The MD publisher and strategies should run on the same NUMA node.

Only the most latency sensitive strategies need this setup. 
Less sensitive strategies can run on separate NUMA nodes. 

There can also be multiple ring buffers.  The MD just update 8 ring buffers
for example- and that lowers the coherence traffic by 8.  Distribute the 
strategy consumers across the 8 ring buffers.







