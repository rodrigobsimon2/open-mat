#!/bin/bash
# isoget.sh OUTDIR PATH... : copy disc files by the offsets of analysis/xdvdfs_inventory.json
out="$1"; shift
iso="UFC Undisputed 3 (USA, Europe) (En,Fr,De,Es,It,Pt)/UFC Undisputed 3 (USA, Europe) (En,Fr,De,Es,It,Pt).iso"
for p in "$@"; do
  blk=$(/usr/bin/grep -F -A3 "\"path\": \"$p\"," analysis/xdvdfs_inventory.json)
  off=$(echo "$blk" | sed -n 's/.*"iso_offset": \([0-9]*\).*/\1/p'); size=$(echo "$blk" | sed -n 's/.*"size": \([0-9]*\).*/\1/p')
  o="$out/$(echo "$p" | tr / _)"
  timeout 120 dd if="$iso" of="$o" bs=1M iflag=skip_bytes,count_bytes skip=$off count=$size status=none
  echo "$o $size"
done
