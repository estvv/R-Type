#!/bin/bash
set -e

INTERFACE="lo"
DELAY="${2:-100}ms"
LOSS="${3:-0}%"

GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m'

if [ "$EUID" -ne 0 ]; then
    echo -e "${RED}This script needs sudo.${NC}"
    echo "Usage: sudo ./lag.sh <start|stop|status>"
    exit 1
fi

reset_tc() {
    tc qdisc del dev "$INTERFACE" root 2>/dev/null || true
}

case "$1" in
    start)
        echo -e "${YELLOW}Config lag on $INTERFACE...${NC}"

        reset_tc

        if [ "$LOSS" != "0%" ]; then
            tc qdisc add dev "$INTERFACE" root netem delay "$DELAY" loss "$LOSS"
            echo -e "${GREEN}Lag activated: ${DELAY} delay + ${LOSS} loss on ${INTERFACE}.${NC}"
        else
            tc qdisc add dev "$INTERFACE" root netem delay "$DELAY"
            echo -e "${GREEN}Lag activated: ${DELAY} delay on ${INTERFACE}.${NC}"
        fi
        ;;

    stop)
        echo -e "${YELLOW}Stopping lag simulation...${NC}"
        reset_tc
        echo -e "${GREEN}Lag disabled. Network normal.${NC}"
        ;;

    status)
        echo -e "${YELLOW}Current status of interface $INTERFACE:${NC}"
        RESULT=$(tc qdisc show dev "$INTERFACE" | grep netem)

        if [ -z "$RESULT" ]; then
            echo -e "Nothing to report. (No artificial lag)"
        else
            echo -e "${GREEN}$RESULT${NC}"
        fi
        ;;

    *)
        echo "Usage: sudo ./lag.sh {start|stop|status}"
        exit 1
        ;;
esac
