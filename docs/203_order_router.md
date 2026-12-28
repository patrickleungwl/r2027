# order router

## challenge

buy 100,000 shares, limit price $50, complete within 10 seconds.
5 venues with different staleness, fees/rebates/ fill probability,
venue message rate limits, overfill risk.

## core architecture

order-manager
    keeps track of
    - each target order state
        - target quantity, filled quantity, limit price, target time deadline
    - each target order's child orders across venues

market-data
    each venue's bid-ask, timestamp

venue-stats
    each venue's fill rate, latency, by time of day

allocation-engine
    target size, filled-size 

venue-gateways
    translate child orders into each venue's protocol, enforce message rate 
    limits, reports acks, fills, rejects, cancels

## thoughts

Orders to each venue may or may not fill- based on aggressiveness, staleness
of quotes, each venue's volume --- all should be tallied up in a fill 
probability stat for each venue.

Let's look at the extremes- go all in aggressive, pay as the prices move up. 
Fill rate would be very high and complete quickly.

At the other extreme, lay in wait all passive.  And probably never get filled.

The solution is in the middle, a mix of both states.

## idea

The idea is to maintain a fill target over the 10 seconds. 

First take whatever is available at a limit price of 50.  Use IOC orders 
for whatever is available, usually less than the 100,000 target.

Can send more to dark pools, can fill without sending buy signal to market 
(until they get filled and posted, that is).

Then send MPL and passive orders for the remainder.  Be aware of possible 
overfills.

At seconds 8-9, should already have most filled.  If not, start spraying 
aggressive orders, pay the spread.


## how to allocate

Should have each venue's expected cost per share.
Allocate to the cheapest venue first.  Then the next and so on.


