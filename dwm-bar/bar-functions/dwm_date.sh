#!/bin/sh

# A dwm_bar function that shows the current date and time in Chinese style
# Example: 📆 09月10日 周三 14:35

dwm_date () {
    # Map weekday numbers (1=Mon .. 7=Sun) to 周X
    WEEKDAY=$(date +%u)
    case $WEEKDAY in
        1) WEEKDAY_CN="一" ;;
        2) WEEKDAY_CN="二" ;;
        3) WEEKDAY_CN="三" ;;
        4) WEEKDAY_CN="四" ;;
        5) WEEKDAY_CN="五" ;;
        6) WEEKDAY_CN="六" ;;
        7) WEEKDAY_CN="日" ;;
    esac

    if [ "$IDENTIFIER" = "unicode" ]; then
        printf " %s 周%s %s" "$(date "+%m月%d日")" "$WEEKDAY_CN" "$(date "+%H:%M")"
    else
        printf "DAT %s 周%s %s" "$(date "+%m月%d日")" "$WEEKDAY_CN" "$(date "+%H:%M")"
    fi
    printf "%s\n" "$SEP2"
}