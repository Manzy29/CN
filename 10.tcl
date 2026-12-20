# Create Simulator
set ns [new Simulator]

# Open Trace File
set tf [open exp10.tr w]
$ns trace-all $tf

# Open NAM File
set nf [open exp10.nam w]
$ns namtrace-all $nf

# Create Nodes
set n0 [$ns node]
set n1 [$ns node]
set n2 [$ns node]

# Create Duplex Links
$ns duplex-link $n0 $n1 1Mb 10ms DropTail
$ns duplex-link $n1 $n2 500Kb 10ms DropTail

# Set Queue Size
$ns queue-limit $n0 $n1 10
$ns queue-limit $n1 $n2 5

# Set Link Orientation
$ns duplex-link-op $n0 $n1 orient right
$ns duplex-link-op $n1 $n2 orient right

# Create UDP Agent
set udp [new Agent/UDP]
$ns attach-agent $n0 $udp

# Create Null Agent
set null [new Agent/Null]
$ns attach-agent $n2 $null

# Connect Agents
$ns connect $udp $null

# Create CBR Traffic
set cbr [new Application/Traffic/CBR]
$cbr set packetSize_ 1000
$cbr set interval_ 0.005
$cbr attach-agent $udp

# Start and Stop Traffic
$ns at 0.5 "$cbr start"
$ns at 4.5 "$cbr stop"

# Finish Procedure
proc finish {} {
    global ns tf nf

    $ns flush-trace
    close $tf
    close $nf

    # Count dropped packets using grep (catch prevents error if drops == 0)
    catch {exec grep -c "^d" exp10.tr} drops
    puts "Total Packets Dropped = $drops"

    exec nam exp10.nam &
    exit 0
}

# End Simulation
$ns at 5.0 "finish"
$ns run
