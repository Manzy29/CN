# Create Simulator
set ns [new Simulator]

# Open Trace File
set tf [open exp11.tr w]
$ns trace-all $tf

# Open NAM File
set nf [open exp11.nam w]
$ns namtrace-all $nf

# Create Six Nodes
set n0 [$ns node]
set n1 [$ns node]
set n2 [$ns node]
set n3 [$ns node]
set n4 [$ns node]
set n5 [$ns node]

# Create Network Topology
$ns duplex-link $n0 $n1 1Mb 10ms DropTail
$ns duplex-link $n0 $n2 1Mb 10ms DropTail
$ns duplex-link $n1 $n3 500Kb 10ms DropTail
$ns duplex-link $n2 $n3 500Kb 10ms DropTail
$ns duplex-link $n3 $n4 500Kb 10ms DropTail
$ns duplex-link $n4 $n5 1Mb 10ms DropTail

# Set Queue Size
$ns queue-limit $n1 $n3 5
$ns queue-limit $n3 $n4 5

# Create Ping Agents
set ping0 [new Agent/Ping]
set ping1 [new Agent/Ping]

# Attach Agents
$ns attach-agent $n0 $ping0
$ns attach-agent $n5 $ping1

# Connect Ping Agents
$ns connect $ping0 $ping1

# Define Ping Reply Procedure
Agent/Ping instproc recv {from rtt} {
    $self instvar node_
    puts "Node [$node_ id] received reply from $from with RTT $rtt ms"
}

# Create UDP Traffic
set udp [new Agent/UDP]
$ns attach-agent $n1 $udp

# Create Null Agent
set null [new Agent/Null]
$ns attach-agent $n4 $null

# Connect UDP and Null Agents
$ns connect $udp $null

# Create CBR Traffic
set cbr [new Application/Traffic/CBR]
$cbr set packetSize_ 1000
$cbr set interval_ 0.001
$cbr attach-agent $udp

# Schedule Ping Messages
$ns at 0.5 "$ping0 send"
$ns at 1.0 "$ping0 send"
$ns at 1.5 "$ping0 send"
$ns at 2.0 "$ping0 send"
$ns at 2.5 "$ping0 send"

# Start and Stop Traffic
$ns at 0.3 "$cbr start"
$ns at 4.0 "$cbr stop"

# Finish Procedure
proc finish {} {
    global ns tf nf

    $ns flush-trace
    close $tf
    close $nf

    catch {exec grep -c "^d" exp11.tr} drops
    puts "Total Packets Dropped = $drops"

    exec nam exp11.nam &
    exit 0
}

# End Simulation
$ns at 5.0 "finish"
$ns run
