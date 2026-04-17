#!/bin/bash

# Checking arguments
if [ $# -ne 3 ]; then
    echo "Usage: bash detect.sh <clean_log.csv> <whitelist.txt> <output.sh>"
    exit 1
fi

# Storing inputs
logfile="$1"
whitelist="$2"
output="$3"

# Clearing output file if it already exists
> "$output"

# The plan here:
#   1) Find all failed login attempts
#   2) Extract IP using regex (since structure can be messy)
#   3) Count how many times each IP fails
#   4) If count > 10 → check whitelist manually
#   5) If not whitelisted → block it

awk '
/Failed password/ {

    # Extracting IP in a robust way
    if(match($0, /ip *= *[0-9.]+/)){
        ip_str = substr($0, RSTART, RLENGTH)
        split(ip_str, a, "=")

        ip = a[2]

        # Removing any extra spaces just in case
        gsub(/ /, "", ip)

        count[ip]++
    }
}
END {

    # Printing only those IPs which crossed threshold
    for(ip in count){
        if(count[ip] > 10){
            printf("%s %d\n", ip, count[ip])
        }
    }
}' "$logfile" | while read ip cnt; do

    found=0

    # Manual whitelist check (since grep -f is not allowed)
    while read wip; do

        # Removing hidden spaces / CR characters
        wip=$(echo "$wip" | tr -d ' \r')

        if [ "$ip" = "$wip" ]; then
            found=1
            break
        fi

    done < "$whitelist"

    # If not in whitelist → block
    if [ $found -eq 0 ]; then
        echo "iptables -A INPUT -s $ip -j DROP # Blocked after $cnt failed attempts" >> "$output"
    fi

done

echo "Firewall rules written to $output"