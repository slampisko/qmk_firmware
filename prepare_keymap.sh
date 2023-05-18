#!/bin/bash
# Converts QMK Configurator JSON to keymap.c and adds the steno include.

# Run this file from the qmk_firmware folder and pass your keyboard, keymap name
# and path to the QMK Configurator JSON
# Then, compile or flash using QMK as needed

if [ -z "$5" ]; then 
    echo usage: $0 -kb keyboard -km keymap path/to/keymap.json
    exit
fi

while [ -n "$1" ]
do
case "$1" in
-kb) KEYBOARD=$2
shift ;;
-km) KEYMAP="$2"
shift ;;
--) shift
break ;;
esac
JSON_PATH=$1
shift
done

KEYMAP_FOLDER="keyboards/$KEYBOARD/keymaps/$KEYMAP";
# Convert the configurator keymap to keymap.c
qmk json2c $JSON_PATH > $KEYMAP_FOLDER/keymap.c;
# Insert the steno keymap include
sed -i '2 i #include "keymap_steno.h"' $KEYMAP_FOLDER/keymap.c;
