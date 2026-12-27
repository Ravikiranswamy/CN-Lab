# Create Simulator
set ns [new Simulator]

# Open trace and NAM files
set tr [open prog1.tr w]
$ns trace-all $tr

set nf [open prog1.nam w]
$ns namtrace-all $nf

# Finish procedure
proc Finish {} {
    global ns tr nf
    $ns flush-trace
    close $tr
    close $nf
    exec nam prog1.nam &
    exit 0
}

# Create three nodes
set n0 [$ns node]
set n1 [$ns node]
set n2 [$ns node]

# Connect nodes
$ns duplex-link $n0 $n1 1Mb 10ms DropTail
$ns duplex-link $n1 $n2 1Mb 10ms DropTail

# Set queue limits
$ns queue-limit $n0 $n1 10
$ns queue-limit $n1 $n2 10

# Create UDP agent
set udp [new Agent/UDP]
$ns attach-agent $n0 $udp

# Create Null agent
set null [new Agent/Null]
$ns attach-agent $n2 $null

# Connect agents
$ns connect $udp $null

# Create CBR traffic
set cbr [new Application/Traffic/CBR]
$cbr set packetSize_ 100
$cbr set rate_ 1Mb
$cbr attach-agent $udp

# Schedule events
$ns at 0.5 "$cbr start"
$ns at 4.5 "$cbr stop"
$ns at 5.0 "Finish"

# Run simulation
$ns run
