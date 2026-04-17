#!/bin/bash

# Checking if correct number of arguments are passed
if [ $# -ne 1 ]; then
    echo "Usage: bash sanitize.sh <auth.log>"
    exit 1
fi

# Storing input and output file names
input="$1"
output="clean_log.csv"

# The idea here is simple:
#   1) Remove corrupted lines completely
#   2) Replace root/admin with SYS_ADMIN
#   3) Convert everything into a clean CSV format (| → ,)

sed -e '/\[CORRUPT-DATA\]/d' \
    -e 's/user=root/user=SYS_ADMIN/g' \
    -e 's/user=admin/user=SYS_ADMIN/g' \
    -e 's/|/,/g' \
    "$input" > "$output"

# Just informing that the file has been created
echo "Sanitized log saved to $output"