# infiniband

## what is it 

InfiniBand is the transport (fabric) carrying a multicast (UDP). 

## How a message gets from CG to MENG

CG publishes its stream to a multicast group (mcsend).
TXN subscribes (mcrecv).
TXN restamps it onto the TXN group.
Every module on the partition (MENG, GF, TDMD...) subscribed to the TXN
group (mcrecv) receives the same copy.

One send, N delivers.  A module neither cares nor knows which peer 
consumes its stream.

mcrecv/mcsend rows are per group membership.

data/m2conf connects each module to named streams.  These are multicast
groups carrying sequence streams.  

---

In arca pillar,

    mcgrp
        <env>.<txnpart>.<name>
        defines a multicast group per stream
        TXN, CTL, CTR, per module group, with a Quality of service QOS

        m2perf_p1.txn-1.LPBK.0-A    svclevel:low


    mcsend

        <module>/<group>
        which groups this module publishes its output streams to

        m2perf_p1.txn-1.LPBK.0-A/m2perf_p1.txn-2.CTL
        m2perf_p1.txn-1.LPBK.0-A/m2perf_p1.txn-2.LPBK


    mcrecv
        <module>/<group>
        which groups this module subscribes to

        m2perf_p1.txn-1.LPBK.0-A/m2perf_p1.txn-1.TXN


    rmcsend
        <module>/<stream>
        which groups a module publish its sequenced/reliable dataout
    
    rmcrecv

    modport
        <module>.<name>
        TCP listen ports- for external client tools- REST, playback, m2read

---
## how CG talks to MENG

CG writes to TXN- which stamps/sequences it- and TXN publishes it to a 
multicase group- that MENG is subscribed to

    MsgHeader_FmtStream(*m2_lib::_db.c_dataout, msg) ->
    
TXN config

Here TXN receives CG's stream:

    m2dev_ci1.txn-9.TXN.0-A/m2dev_ci1.txn-9.CG_ADM

MENG subscribes to TXN and CTL

    m2dev_ci1.txn-1.MENG.0-A/m2dev_ci1.txn-1.TXN
    m2dev_ci1.txn-1.MENG.0-A/m2dev_ci1.txn-1.CTL

The whole flow

    CG stream, CG's own seq ---> CG multicast group
                                        |
                                        V
                                  subscribers

    TXN subscriber restamps the CG msg with TXN sequence num

    TXN stream, TXN's own seq ---> TXN multicast group
                                        |
                                        V
                                  subscribers

    MENG, TIF... are TXN subscribers

When MENG reads the CG msg, the msg contains the TXN's seq num 
plus the CG as a payload with its own stream and seq num.

TXN is the ultimate timing sequence decider.

