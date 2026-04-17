#!/bin/bash

# Checking arguments
if [ $# -ne 1 ]; then
    echo "Usage: bash timeline.sh <clean_log.csv>"
    exit 1
fi

logfile="$1"

# Extract hour using regex instead of splitting columns

awk '
/Failed password/ {

    if(match($0, /[0-9]{2}:[0-9]{2}:[0-9]{2}/)){
        time_str = substr($0, RSTART, RLENGTH)

        hour = substr(time_str, 1, 2)

        count[hour]++
    }
}
END {
    for(i=0;i<24;i++){
        h=sprintf("%02d", i)
        if(count[h] > 0){
            printf("Hour %s: %d failed attempts\n", h, count[h])
        }
    }
}' "$logfile"