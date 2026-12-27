# risk checker

## the challenge

50 strategies sending orders.  Each order needs a risk check before sending out
the order.  The time constraint is 2us at the 99% percentile. 


## no go on bad idea

Keeping one risk checker for 50 strategies is a bad idea.  Each process would 
need to do a IPC (interprocess call) to the risk checker.

There are many kinds of IPCs- any kind that depends on a kernel 

What is 2us at the 99% percentile?

It means 99% of orders must pass risk check within 2us. 
1 microsec = 1e-6
1 nanosec  = 1e-9
1 millsec  = 1e-3

### what are the IPC calls?

- pipes
- sockets
- shared memory
- signals
- eventfd

Shared memory is the fastest.  


## the design

Each strategy contains a library that checks risk.  This avoids any kind of 
IPC to a single RC. 

In the shared memory region, keep 
- a global kill-switch 
- switches for each strategy
- limits per strategy by symbol

For credit limits, split credit at startup amongst the 50 strategies.
A glboal credit rebalancer process can update the shared memory limit 
every few milliseconds- this is not urgent- to rebalance un-used credits
amongst strategies.

### counting open orders

As soon as a strat fires an order, count that as used credit- even when the
order is not acked.  This falls on being conservative.

### sharding by symbol

Each strategy takes on control of only 1 or a few set of symbols.  
This set depends on the daily order volume- to be rebalanced nightly.

## crash-failure scenarios

If the credit limit rebalancer dies, each strategy process contains to 
trade its own limit. 

After a restart, the rebalancer/coordinator writes to the same 
/dev/shm spot, nmaps it- and it writes to the same spot after a restart.

The rebalancer, after a restart, must get an accurate count of outstanding
orders/risks and update the total global state in the shared memory spot.


## overfill risk

An order to the exchange comes with an order ID. 
A modify to an existing order goes out with that order ID. 
If the first order was already filled, the modify returns with a 
too-late-to-cancel reject because the modify is implemented underneath
as a cancel and replace. 

On single exchanges, given this, this is minimal risk of an overfill.
The overfill problem can exist if these are orders across multiple venues.
So there are two orders, one each to different exchanges.  One can get filled
without the second order knowing.  

Also for quotes, however, every quote is interpreted as a new order.
If the first quote was filled, the second quote is recognized as a new
order.

There is risk control on the exchange side to pull out of a series if it
gets hit n number of times or more within a 100ms.


## cancel-on-disconnect

After a disconnect, cannot count on the exchange to disconnect.  We do not 
outsource our correctness to a venue. 

We reconnect and get a list of live orders, if any. 

Cancels go out the door in front of risk-increasing new orders.










