#!/bin/bash
# ypc.sh FILE.ypc.yz: node table of a cutscene payload (pms/pb): name, type, id, parent/attach word, 4 offsets; dummy bone names
f="$1"; raw="${f%.yz}.raw"
tail -c +17 "$f" | perl -MCompress::Zlib -e 'undef $/; my $d=<STDIN>; my ($i)=inflateInit(); my ($o)=$i->inflate($d); print $o' > "$raw"
n=$((0x$(xxd -s 0x24 -l 2 -p "$raw")))
echo "$(basename "$f") plain=$(stat -c %s "$raw") nodes=$n"
for i in $(seq 0 $((n-1))); do o=$((0x3c+i*0x30)); name=$(dd if="$raw" bs=1 skip=$o count=16 status=none | tr -d '\0')
  w=$(xxd -s $((o+0x10)) -l 0x20 -p "$raw" | tr -d '\n' | sed 's/\(........\)/\1 /g'); extra=""
  set -- $w
  if [ "$1" = 00000008 ]; then p=$((0x$4+0x20)); extra=" bone='$(dd if="$raw" bs=1 skip=$p count=16 status=none | tr -d '\0')' parent_node=$((0x${3:0:4}))"; fi
  echo "  [$i] $name: $w$extra"; done
