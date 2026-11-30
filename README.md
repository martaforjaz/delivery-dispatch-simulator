# Delivery Dispatch Simulator

A delivery dispatcher must track available vehicles, pending orders, and elapsed time. This NOVA FCT Algorithms and Data Structures project simulates those operations through a text command interface. The recovered final-phase source implements separate abstractions for the base, orders, vehicles, and collections.

## Run

```sh
make
./dispatch < examples/basic.txt
```

The bundled fixture adds a vehicle, removes it, registers another, advances the clock, and exits. Output is in Portuguese, following the original command interface.
