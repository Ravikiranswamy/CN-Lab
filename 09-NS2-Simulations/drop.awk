{
    if ($1 == "d")
        dropped++
}
END {
    print "Total packets dropped:", dropped
}
