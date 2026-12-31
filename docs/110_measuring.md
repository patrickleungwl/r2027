# measuring

## perf

std::chrono::steady_clock() aout 25ns overhead each call.  This stays in 
user space. 

    auto t0 = std::chrono::steady_clock::now();
    // do work here
    auto t1 = std::chrono::steady_clock::now();

    auto d1_us = std::chrono::duration_cast<std::chrono::microseconds>(t1-t0);
    auto d2_us = std::chrono::duration<double, std::chrono::microseconds>(t1-t0);

    std::cout << d1_us.count() << '\n';
    std::cout << d2_us.count() << '\n';



## p99

p50 is the median.  half are faster, half are slower.  This is normal behavior.
p99 is 1 in 100.  Sometimes this run is slower, some regular interference, interrupts.
p99.9 is 1 in 1000.  Rare events, page faults, reallocations.
max is the worst case. 
avg or mean- averages out the best and worst case into one numeber, no good.

    std::vector<double> v;
    std::sort(v.begin(), v.end());
    double last = static_cast<double>(ns.size() - 1);
    auto pct = [&](double p) {
        return ns[static_cast<std::size_t>(p * last)];
    };
    // pct(0.50)
    // pct(0.99)
    // pct(0.999)

## what it looks like

A process with jitter - random delays/interrupts- would show up with long
time-duration tails- because rare events slow down a normally fast process.


        x
       xxx
     xxxxxxxx
    xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    time 0                                      time 100

A process with low jitter- not exposed to randomness- have short tails- 

        x
       xxx
     xxxxxxxx
    xxxxxxxxxxxxxxxxxxxx

    time 0       time 30








