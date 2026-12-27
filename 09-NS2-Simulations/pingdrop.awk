{
    if ($1 == "d" && $5 == "ping")
        dropped++
}
END {
    print "Ping packets dropped:", dropped
}
