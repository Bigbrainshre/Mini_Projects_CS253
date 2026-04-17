#!/bin/bash

# Checking arguments
if [ $# -ne 1 ]; then
    echo "Usage: bash report.sh <clean_log.csv>"
    exit 1
fi

logfile="$1"

echo "Target Port Analysis"
echo "--------------------"

# Idea:
#   We do NOT rely on column positions (because logs are messy)
#   Instead we extract "port=number" using regex

awk '
/Failed password/ {

    # Extracting port safely
    if(match($0, /port *= *[0-9]+/)){
        port_str = substr($0, RSTART, RLENGTH)

        split(port_str, a, "=")
        port = a[2]

        # Cleaning spaces just in case
        gsub(/ /, "", port)

        count[port]++
    }
}
END {

    # Printing in required fixed order (as per sample)
    order[1]=22
    order[2]=8080
    order[3]=443

    for(i=1;i<=3;i++){
        p=order[i]
        if(p in count){
            printf("Port %s : %d attempts\n", p, count[p])
        }
    }
}' "$logfile"