#!/bin/bash

# port_report.sh - Simple Port Scanner Report
# This script scans common ports on a target IP and saves results to a file.

# Check if target IP was provided
if [ -z "$1" ]; then
    echo "Usage: $0 <target_ip>"
    echo "Example: $0 192.168.1.1"
    exit 1
fi

TARGET=$1
DATE=$(date +%Y-%m-%d_%H-%M-%S)
OUTPUT_FILE="scan_${TARGET}_${DATE}.txt"

# Common ports to scan
PORTS=(21 22 80 443 3306)

echo "================================================"
echo " Port Scanner Report"
echo " Target : $TARGET"
echo " Date   : $DATE"
echo "================================================"
echo ""

# Write header to output file
echo "================================================" > "$OUTPUT_FILE"
echo " Port Scanner Report"                            >> "$OUTPUT_FILE"
echo " Target : $TARGET"                              >> "$OUTPUT_FILE"
echo " Date   : $DATE"                                >> "$OUTPUT_FILE"
echo "================================================" >> "$OUTPUT_FILE"
echo ""                                               >> "$OUTPUT_FILE"

OPEN_COUNT=0

# Scan each port
for PORT in "${PORTS[@]}"; do
    # Use /dev/tcp to check if port is open (timeout after 2 seconds)
    (echo >/dev/tcp/$TARGET/$PORT) 2>/dev/null
    if [ $? -eq 0 ]; then
        STATUS="OPEN"
        OPEN_COUNT=$((OPEN_COUNT + 1))
    else
        STATUS="CLOSED"
    fi

    echo "Port $PORT : $STATUS"
    echo "Port $PORT : $STATUS" >> "$OUTPUT_FILE"
done

echo ""
echo "------------------------------------------------"
echo "Summary: Total open ports found = $OPEN_COUNT"
echo "Results saved to: $OUTPUT_FILE"
echo "------------------------------------------------"

echo ""                                                      >> "$OUTPUT_FILE"
echo "------------------------------------------------"      >> "$OUTPUT_FILE"
echo "Summary: Total open ports found = $OPEN_COUNT"        >> "$OUTPUT_FILE"
echo "------------------------------------------------"      >> "$OUTPUT_FILE"
