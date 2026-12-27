# Create Simulator
set ns [new Simulator]

# Open trace and NAM files
set tr [open prog2.tr w]
$ns trace-all $tr

set nf [open prog2.nam w]
$ns namtrace-all $nf

# Finish procedure
proc Finish {} {
    global ns tr nf
    $ns flush-trace
    close $tr
    close $nf
    exec nam prog2.nam &
    exit 0
}

# Create six nodes
for {set i 0} {$i < 6} {incr i} {
    set n($i) [$ns node]
}

# Connect nodes
for {set i 0} {$i < 5} {incr i} {
    $ns duplex-link $n($i) $n([expr $i+1]) 0.1Mb 10ms DropTail
}

# Create ping agents
set p0 [new Agent/Ping]
set p1 [new Agent/Ping]

$ns attach-agent $n(0) $p0
$ns attach-agent $n(5) $p1
$ns connect $p0 $p1

# Set queue limit
$ns queue-limit $n(2) $n(3) 2

# Create UDP agent
set udp [new Agent/UDP]
$ns attach-agent $n(2) $udp

# Create Null agent
set null [new Agent/Null]
$ns attach-agent $n(4) $null

# Connect agents
$ns connect $udp $null

# Create CBR traffic
set cbr [new Application/Traffic/CBR]
$cbr set packetSize_ 500
$cbr set rate_ 1Mb
$cbr attach-agent $udp

# Schedule events
$ns at 0.2 "$p0 send"
$ns at 0.4 "$p1 send"
$ns at 0.4 "$cbr start"
$ns at 0.8 "$p0 send"
$ns at 1.0 "$p1 send"
$ns at 1.2 "$cbr stop"
$ns at 1.4 "$p0 send"
$ns at 1.6 "$p1 send"
$ns at 1.8 "Finish"

# Run simulation
$ns run
